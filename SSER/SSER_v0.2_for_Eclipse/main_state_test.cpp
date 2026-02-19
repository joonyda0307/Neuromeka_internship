/**
 * @file main_state_test.cpp
 * @brief CiA402 State Machine Test for JD10 (Axis 1-3) and GSA56 (Axis 4-6)
 * 
 * This test program allows manual control of CiA402 state transitions
 * for all 6 axes using keyboard commands.
 * 
 * Build: Replace main.cpp with this file or modify CMakeLists.txt
 */

#ifndef __XENO__
#define __XENO__
#endif

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/mman.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <time.h>
#include <sys/ioctl.h>
#include <math.h>

#include "ECRTObject.h"
#include "ECS-Synapticon-JD.h"
#include "ECS-ET-3AxisController.h"

/*******************************************************************************
 * Global Variables
 ******************************************************************************/
ECS_SYNAPTICON_JD jd[3];
ECS_ET_3AXIS_CONTROLLER ecs_et;
ECRTMaster ecat_master;

// Test mode control
bool test_running = true;
bool manual_control_mode = true;  // true: manual controlword, false: auto state machine

// Manual controlword for each axis (for testing)
uint16_t jd_controlword[3] = {0x00, 0x00, 0x00};      // JD10 axes 1-3
uint16_t gsa_controlword[3] = {0x00, 0x00, 0x00};     // GSA56 axes 4-6

/*******************************************************************************
 * CiA402 State Definitions
 ******************************************************************************/
typedef enum {
    CMD_NONE = 0,
    CMD_DISABLE_VOLTAGE,    // 0x00 -> SWITCH_ON_DISABLED
    CMD_SHUTDOWN,           // 0x06 -> READY_TO_SWITCH_ON
    CMD_SWITCH_ON,          // 0x07 -> SWITCHED_ON
    CMD_ENABLE_OP,          // 0x0F -> OPERATION_ENABLED
    CMD_QUICK_STOP,         // 0x02 -> QUICK_STOP_ACTIVE
    CMD_FAULT_RESET,        // 0x80 -> Reset fault
} CiA402Command_t;

// ControlWord values for each command
const uint16_t CW_VALUES[] = {
    0x00,   // CMD_NONE
    0x00,   // CMD_DISABLE_VOLTAGE
    0x06,   // CMD_SHUTDOWN
    0x07,   // CMD_SWITCH_ON
    0x0F,   // CMD_ENABLE_OP
    0x02,   // CMD_QUICK_STOP
    0x80,   // CMD_FAULT_RESET
};

const char* CW_NAMES[] = {
    "NONE",
    "DISABLE_VOLTAGE (0x00)",
    "SHUTDOWN (0x06)",
    "SWITCH_ON (0x07)",
    "ENABLE_OP (0x0F)",
    "QUICK_STOP (0x02)",
    "FAULT_RESET (0x80)",
};

/*******************************************************************************
 * Utility Functions
 ******************************************************************************/
int getch(void)
{
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int kb_hit(void)
{
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void stop_system(int signum = 0)
{
    printf("\n\e[31;1mSystem Stopped!\e[0m\n");
    test_running = false;
    ecat_master.stop_cyclic_pdo_process();
    usleep(1000000);
    exit(1);
}

/*******************************************************************************
 * State Display Functions
 ******************************************************************************/
// Get CiA402 state name from JD10 StatusWord
const char* get_jd_state_str(uint16_t sw)
{
    if (sw & 0x08) return "FAULT ";   // Fault (bit 3)
    if ((sw & 0x6F) == 0x27) return "OP_EN ";  // Operation Enabled
    if ((sw & 0x6F) == 0x23) return "SW_ON ";  // Switched On
    if ((sw & 0x6F) == 0x21) return "READY ";  // Ready to Switch On
    if ((sw & 0x4F) == 0x40) return "DISAB ";  // Switch On Disabled
    if ((sw & 0x4F) == 0x0F) return "QSTOP ";  // Quick Stop Active
    return "-----";
}

// Get state name from GSA56 CiA402 state enum
const char* get_gsa_state_str(CiA402State_t state)
{
    switch(state) {
        case CIA402_NOT_READY_TO_SWITCH_ON: return "N_RDY ";
        case CIA402_SWITCH_ON_DISABLED:     return "DISAB ";
        case CIA402_READY_TO_SWITCH_ON:     return "READY ";
        case CIA402_SWITCHED_ON:            return "SW_ON ";
        case CIA402_OPERATION_ENABLED:      return "OP_EN ";
        case CIA402_QUICK_STOP_ACTIVE:      return "QSTOP ";
        case CIA402_FAULT_REACTION_ACTIVE:  return "FLT_R ";
        case CIA402_FAULT:                  return "FAULT ";
        default:                            return "-----";
    }
}

// Parse JD10 StatusWord to CiA402 state
CiA402State_t parse_jd_statusword(uint16_t sw)
{
    if (sw & 0x08) return CIA402_FAULT;
    if ((sw & 0x6F) == 0x27) return CIA402_OPERATION_ENABLED;
    if ((sw & 0x6F) == 0x23) return CIA402_SWITCHED_ON;
    if ((sw & 0x6F) == 0x21) return CIA402_READY_TO_SWITCH_ON;
    if ((sw & 0x4F) == 0x40) return CIA402_SWITCH_ON_DISABLED;
    if ((sw & 0x4F) == 0x0F) return CIA402_QUICK_STOP_ACTIVE;
    return CIA402_NOT_READY_TO_SWITCH_ON;
}


/*******************************************************************************
 * State Display - Real-time Monitor
 ******************************************************************************/
void display_state_monitor(void)
{
    static int update_cnt = 0;
    update_cnt++;
    
    // Update every 100ms (assuming 1kHz loop)
    if (update_cnt < 100) return;
    update_cnt = 0;
    
    // Clear line and print header
    printf("\033[2J\033[H");  // Clear screen
    
    printf("=======================================================================\n");
    printf("           CiA402 State Machine Test - Manual Control Mode\n");
    printf("=======================================================================\n\n");
    
    // EtherCAT Status
    printf("EtherCAT Status: ");
    bool all_op = true;
    for(int i = 0; i < 3; i++) {
        if(!jd[i].ec_slave.state.operational) all_op = false;
    }
    if(!ecs_et.ec_slave.state.operational) all_op = false;
    
    if(all_op) {
        printf("\e[32mALL OPERATIONAL\e[0m\n\n");
    } else {
        printf("\e[33mPREPARING... AL:[%d %d %d %d]\e[0m\n\n",
               jd[0].ec_slave.state.al_state,
               jd[1].ec_slave.state.al_state,
               jd[2].ec_slave.state.al_state,
               ecs_et.ec_slave.state.al_state);
    }
    
    // Table Header
    printf("+---------+--------+--------+--------+--------+--------+--------+\n");
    printf("|  Axis   |   1    |   2    |   3    |   4    |   5    |   6    |\n");
    printf("|  Motor  |  JD10  |  JD10  |  JD10  | GSA56  | GSA56  | GSA56  |\n");
    printf("+---------+--------+--------+--------+--------+--------+--------+\n");
    
    // Current State
    printf("| State   | %s | %s | %s | %s | %s | %s |\n",
           get_jd_state_str(jd[0].tx_pdo.statusword),
           get_jd_state_str(jd[1].tx_pdo.statusword),
           get_jd_state_str(jd[2].tx_pdo.statusword),
           get_gsa_state_str(ecs_et.get_axis_cia402_state(0)),
           get_gsa_state_str(ecs_et.get_axis_cia402_state(1)),
           get_gsa_state_str(ecs_et.get_axis_cia402_state(2)));
    
    // StatusWord / Raw Status (new CiA402 PDO: individual StatusWord per motor)
    printf("| SW/Stat |  %04X  |  %04X  |  %04X  |  %04X  |  %04X  |  %04X  |\n",
           jd[0].tx_pdo.statusword,
           jd[1].tx_pdo.statusword,
           jd[2].tx_pdo.statusword,
           ecs_et.tx_pdo.StatusWord1,
           ecs_et.tx_pdo.StatusWord2,
           ecs_et.tx_pdo.StatusWord3);
    
    // ControlWord being sent
    printf("| CW Send |   %02X   |   %02X   |   %02X   |   %02X   |   %02X   |   %02X   |\n",
           jd_controlword[0],
           jd_controlword[1],
           jd_controlword[2],
           gsa_controlword[0],
           gsa_controlword[1],
           gsa_controlword[2]);
    
    printf("+---------+--------+--------+--------+--------+--------+--------+\n\n");
    
    // Position/Velocity/Torque
    printf("Position [deg]: %7.1f %7.1f %7.1f %7.1f %7.1f %7.1f\n",
           jd[0].pos * RAD2DEG,
           jd[1].pos * RAD2DEG,
           jd[2].pos * RAD2DEG,
           ecs_et.axis_state[0].q * RAD2DEG,
           ecs_et.axis_state[1].q * RAD2DEG,
           ecs_et.axis_state[2].q * RAD2DEG);
    
    printf("Torque [Nm]:    %7.2f %7.2f %7.2f %7.2f %7.2f %7.2f\n\n",
           jd[0].torque, jd[1].torque, jd[2].torque,
           ecs_et.axis_state[0].t, ecs_et.axis_state[1].t, ecs_et.axis_state[2].t);
    
    // Commands Help
    printf("=======================================================================\n");
    printf("                         Keyboard Commands\n");
    printf("=======================================================================\n");
    printf(" [0] Disable Voltage (0x00)    - All axes -> SWITCH_ON_DISABLED\n");
    printf(" [1] Shutdown (0x06)           - All axes -> READY_TO_SWITCH_ON\n");
    printf(" [2] Switch On (0x07)          - All axes -> SWITCHED_ON\n");
    printf(" [3] Enable Operation (0x0F)   - All axes -> OPERATION_ENABLED\n");
    printf(" [4] Quick Stop (0x02)         - All axes -> QUICK_STOP_ACTIVE\n");
    printf(" [5] Fault Reset (0x80)        - All axes -> Reset Fault\n");
    printf("-----------------------------------------------------------------------\n");
    printf(" [A] Auto sequence: 0x00 -> 0x06 -> 0x07 -> 0x0F (Servo ON)\n");
    printf(" [D] Auto sequence: 0x07 -> 0x00 (Servo OFF)\n");
    printf("-----------------------------------------------------------------------\n");
    printf(" [J] JD10 only (Axis 1-3)      [G] GSA56 only (Axis 4-6)\n");
    printf(" [B] Both JD10 + GSA56 (default)\n");
    printf("-----------------------------------------------------------------------\n");
    printf(" [Q] Quit program\n");
    printf("=======================================================================\n");
    
    fflush(stdout);
}

/*******************************************************************************
 * ControlWord Application Functions
 ******************************************************************************/
typedef enum {
    TARGET_ALL,
    TARGET_JD_ONLY,
    TARGET_GSA_ONLY
} TargetMotor_t;

TargetMotor_t current_target = TARGET_ALL;

void apply_controlword(uint16_t cw, TargetMotor_t target)
{
    if (target == TARGET_ALL || target == TARGET_JD_ONLY) {
        for (int i = 0; i < 3; i++) {
            jd_controlword[i] = cw;
        }
    }
    
    if (target == TARGET_ALL || target == TARGET_GSA_ONLY) {
        for (int i = 0; i < 3; i++) {
            gsa_controlword[i] = cw;
            // Also update axis_cia402 so encode_pdo_rx_data() uses correct value
            ecs_et.axis_cia402[i].controlword = cw;
        }
    }
    
    printf("\n>> Applied ControlWord 0x%02X to %s\n", cw,
           target == TARGET_ALL ? "ALL axes" :
           target == TARGET_JD_ONLY ? "JD10 (1-3)" : "GSA56 (4-6)");
}

// Auto Servo ON sequence
void auto_servo_on_sequence(TargetMotor_t target)
{
    printf("\n>> Starting Servo ON sequence...\n");
    
    // Step 1: Disable Voltage
    apply_controlword(0x00, target);
    usleep(200000);  // 200ms
    
    // Step 2: Shutdown
    apply_controlword(0x06, target);
    usleep(200000);
    
    // Step 3: Switch On
    apply_controlword(0x07, target);
    usleep(200000);
    
    // Step 4: Enable Operation
    apply_controlword(0x0F, target);
    
    printf(">> Servo ON sequence completed!\n");
}

// Auto Servo OFF sequence
void auto_servo_off_sequence(TargetMotor_t target)
{
    printf("\n>> Starting Servo OFF sequence...\n");
    
    // Step 1: Disable Operation (Switch On)
    apply_controlword(0x07, target);
    usleep(200000);
    
    // Step 2: Disable Voltage
    apply_controlword(0x00, target);
    
    printf(">> Servo OFF sequence completed!\n");
}

/*******************************************************************************
 * PDO Callback - Manual ControlWord Application
 ******************************************************************************/
void test_pdo_callback_jd(void *m, int axis)
{
    // Skip if not operational
    ecrt_slave_config_state(jd[axis].ec_slave.config, &jd[axis].ec_slave.state);
    if (!jd[axis].ec_slave.state.operational)
        return;
    
    // Update slave data (read TxPDO)
    jd[axis].update_slave_data();
    
    // Apply manual controlword instead of auto state machine
    if (manual_control_mode) {
        jd[axis].rx_pdo.controlword = jd_controlword[axis];
        jd[axis].rx_pdo.mode_of_operation = 0x0A;  // CST mode
        jd[axis].rx_pdo.target_torque = 0;         // Zero torque for safety
    }
    
    // Write RxPDO
    jd[axis].update_command_data();
}

void test_pdo_callback_gsa(void *m)
{
    // Skip if not operational
    ecrt_slave_config_state(ecs_et.ec_slave.config, &ecs_et.ec_slave.state);
    if (!ecs_et.ec_slave.state.operational)
        return;
    
    // Update slave data (read TxPDO)
    ecs_et.update_slave_data();
    
    // Apply manual controlword
    if (manual_control_mode) {
        // Zero torque commands for safety (hold current position)
        // Use update_MIT_Command() which handles float-to-raw conversion
        ecs_et.update_MIT_Command(0, ecs_et.axis_state[0].q, 0, 0, 0, 0.1f);
        ecs_et.update_MIT_Command(1, ecs_et.axis_state[1].q, 0, 0, 0, 0.1f);
        ecs_et.update_MIT_Command(2, ecs_et.axis_state[2].q, 0, 0, 0, 0.1f);
        
        // Note: axis_cia402[].controlword is set by apply_controlword()
        // encode_pdo_rx_data() will use it to build ctrl_mode
    }
    
    // Write RxPDO - encode_pdo_rx_data() builds ctrl_mode from axis_cia402[].controlword
    ecs_et.update_command_data();
}

/*******************************************************************************
 * Keyboard Input Handler
 ******************************************************************************/
void process_keyboard_input(void)
{
    if (!kb_hit()) return;
    
    int ch = getch();
    
    switch (ch) {
        // ControlWord Commands
        case '0':
            apply_controlword(0x00, current_target);  // Disable Voltage
            break;
        case '1':
            apply_controlword(0x06, current_target);  // Shutdown
            break;
        case '2':
            apply_controlword(0x07, current_target);  // Switch On
            break;
        case '3':
            apply_controlword(0x0F, current_target);  // Enable Operation
            break;
        case '4':
            apply_controlword(0x02, current_target);  // Quick Stop
            break;
        case '5':
            apply_controlword(0x80, current_target);  // Fault Reset
            break;
            
        // Auto Sequences
        case 'a':
        case 'A':
            auto_servo_on_sequence(current_target);
            break;
        case 'd':
        case 'D':
            auto_servo_off_sequence(current_target);
            break;
            
        // Target Selection
        case 'j':
        case 'J':
            current_target = TARGET_JD_ONLY;
            printf("\n>> Target: JD10 only (Axis 1-3)\n");
            break;
        case 'g':
        case 'G':
            current_target = TARGET_GSA_ONLY;
            printf("\n>> Target: GSA56 only (Axis 4-6)\n");
            break;
        case 'b':
        case 'B':
            current_target = TARGET_ALL;
            printf("\n>> Target: Both JD10 + GSA56 (All axes)\n");
            break;
            
        // Quit
        case 'q':
        case 'Q':
            printf("\n>> Quitting...\n");
            test_running = false;
            break;
            
        default:
            break;
    }
}

/*******************************************************************************
 * Hardware Initialization
 ******************************************************************************/
int InitHardware(void)
{
    // JD10 parameters
    jd[0].set_gear_ratio(2.0 * 9.0);
    jd[1].set_gear_ratio(-2.0 * 9.0);
    jd[2].set_gear_ratio(42.0 / 30.0 * 9.0);

    jd[0].max_torque = 2.0 * 30.0;
    jd[1].max_torque = 2.0 * 30.0;
    jd[2].max_torque = 42.0 / 30.0 * 30.0;

    jd[0].update_parameters();
    jd[1].update_parameters();
    jd[2].update_parameters();

    // GSA56 Controller
    ecs_et.update_parameters();
    
    printf("Hardware Initialized for State Machine Test\n");
    return 0;
}

/*******************************************************************************
 * Main Function
 ******************************************************************************/
int main(int argc, char **argv)
{
    signal(SIGINT, stop_system);
    signal(SIGTERM, stop_system);

    mlockall(MCL_CURRENT | MCL_FUTURE);

    printf("\n");
    printf("=======================================================================\n");
    printf("       CiA402 State Machine Test Program\n");
    printf("       JD10 (Axis 1-3) + GSA56 Endtool (Axis 4-6)\n");
    printf("=======================================================================\n\n");

    // Setup EtherCAT master
    ecat_master.set_first_slave_position(1);
    
    // Setup JD10 slaves with custom callback
    for (int i = 0; i < 3; i++) {
        jd[i].setup();
        
        // Override callback for manual control
        Callback_ECRT_Master cb = [i](void* m) { test_pdo_callback_jd(m, i); };
        jd[i].ec_slave.set_callback_pdo_process(cb);
        
        ecat_master.add_slave(&jd[i].ec_slave);
    }
    
    // Setup GSA56 endtool with custom callback
    ecs_et.setup();
    Callback_ECRT_Master cb_gsa = [](void* m) { test_pdo_callback_gsa(m); };
    ecs_et.ec_slave.set_callback_pdo_process(cb_gsa);
    ecat_master.add_slave(&ecs_et.ec_slave);

    // Setup PDO Domain
    ecat_master.setup_pdo_domain();

    // Activate master
    if (ecat_master.activate_master() != 0) {
        printf("Failed to activate EtherCAT master!\n");
        exit(1);
    }

    // Update PDO pointers
    for (int i = 0; i < 3; i++) {
        jd[i].update_PDO_pointer();
    }
    ecs_et.update_PDO_pointer();

    InitHardware();

    // Start cyclic PDO process
    ecat_master.start_cyclic_pdo_process();
    usleep(500000);  // Wait for EtherCAT to stabilize

    // Initialize with Disable Voltage
    apply_controlword(0x00, TARGET_ALL);

    printf("\nStarting State Machine Test...\n");
    printf("Press keys to send ControlWord commands.\n\n");

    // Main loop
    while (test_running) {
        display_state_monitor();
        process_keyboard_input();
        usleep(100000);  // 100ms update rate
    }

    // Cleanup
    printf("\nDisabling all motors...\n");
    apply_controlword(0x00, TARGET_ALL);
    usleep(500000);

    stop_system();
    
    return 0;
}
