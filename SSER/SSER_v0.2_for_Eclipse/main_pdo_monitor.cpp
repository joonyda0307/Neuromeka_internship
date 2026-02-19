/**
 * @file main_pdo_monitor.cpp
 * @brief GSA56 PDO Map Real-time Monitor
 * 
 * This test program displays TxPDO (feedback from motor) and RxPDO (commands to motor)
 * in real-time, showing all fields of the CiA402-compliant PDO structure.
 * 
 * TxPDO (Board -> PC): StatusWord, Position(0.1mrad), Velocity(0.1mrad/s), Torque(mNm), Mode, Kp/Kd echo
 * RxPDO (PC -> Board): ControlWord, TargetPos(0.1mrad), TargetVel(0.1mrad/s), TargetTorque(mNm), Mode, Kp/Kd(int)
 * 
 * Build: cmake .. && make
 * Usage: ./SSER_v0.2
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
#include <termios.h>
#include <math.h>
#include <time.h>

#include "ECRTObject.h"
#include "ECS-ET-3AxisController.h"
#include "ECS-NRMK-IOModule.h"

/*******************************************************************************
 * Global Variables
 ******************************************************************************/
ECS_NRMK_IOMODULE ecs_nrmk_io;  // Dummy slave for NRMK IO Module (position 0)
ECS_ET_3AXIS_CONTROLLER ecs_et; // Endtool 3-Axis Controller (position 1)
ECRTMaster ecat_master;

static bool run = true;
static int display_mode = 0;  // 0=Both, 1=TxPDO only, 2=RxPDO only
static int update_rate_ms = 100;  // Display update rate in ms

// Test command values (for RxPDO)
static bool enable_test_commands = false;
static float test_target_pos[3] = {0.0f, 0.0f, 0.0f};
static float test_target_vel[3] = {0.0f, 0.0f, 0.0f};
static float test_target_torque[3] = {0.0f, 0.0f, 0.2f};
static float test_kp[3] = {0.0f, 0.0f, 0.0f};
static float test_kd[3] = {0.0f, 0.0f, 0.0f};

/*******************************************************************************
 * Utility Functions
 ******************************************************************************/
void stop_system(int signum = 0)
{
    (void)signum;
    printf("\n\e[31;1mPDO Monitor stopped!\e[0m\n");
    run = false;
    ecat_master.stop_cyclic_pdo_process();
    usleep(300000);
    exit(0);
}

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

/*******************************************************************************
 * CiA402 State Names
 ******************************************************************************/
const char* get_state_str(CiA402State_t state)
{
    switch(state) {
        case CIA402_NOT_READY_TO_SWITCH_ON: return "NOT_READY";
        case CIA402_SWITCH_ON_DISABLED:     return "DISABLED ";
        case CIA402_READY_TO_SWITCH_ON:     return "READY    ";
        case CIA402_SWITCHED_ON:            return "SWITCHED ";
        case CIA402_OPERATION_ENABLED:      return "OP_ENABLE";
        case CIA402_QUICK_STOP_ACTIVE:      return "QUICKSTOP";
        case CIA402_FAULT_REACTION_ACTIVE:  return "FAULT_RCT";
        case CIA402_FAULT:                  return "FAULT    ";
        default:                            return "UNKNOWN  ";
    }
}

const char* get_mode_str(int8_t mode)
{
    switch(mode) {
        case 0:  return "NoMode";
        case 1:  return "PP    ";  // Profile Position
        case 3:  return "PV    ";  // Profile Velocity
        case 4:  return "PT    ";  // Profile Torque
        case 6:  return "Homing";
        case 7:  return "IP    ";  // Interpolated Position
        case 8:  return "CSP   ";  // Cyclic Sync Position
        case 9:  return "CSV   ";  // Cyclic Sync Velocity
        case 10: return "CST   ";  // Cyclic Sync Torque
        default: return "Custom";
    }
}

/*******************************************************************************
 * PDO Display Functions
 ******************************************************************************/
void print_txpdo(void)
{
    printf("\e[36m");  // Cyan
    printf("+-----------------------------------------------------------------------------+\n");
    printf("|                    TxPDO (Board -> PC) - Feedback Data                      |\n");
    printf("+-----------------------------------------------------------------------------+\n");
    printf("| Field                    |   Motor 1   |   Motor 2   |   Motor 3   | Unit  |\n");
    printf("+--------------------------+-------------+-------------+-------------+-------+\n");
    
    // StatusWord (hex and state)
    printf("| StatusWord (0x604x)      |   0x%04X    |   0x%04X    |   0x%04X    |  -    |\n",
           ecs_et.tx_pdo.StatusWord1,
           ecs_et.tx_pdo.StatusWord2,
           ecs_et.tx_pdo.StatusWord3);
    
    printf("|   -> CiA402 State        | %s | %s | %s |  -    |\n",
           get_state_str(ecs_et.get_axis_cia402_state(0)),
           get_state_str(ecs_et.get_axis_cia402_state(1)),
           get_state_str(ecs_et.get_axis_cia402_state(2)));
    
    // Position (raw and converted)
    printf("| PositionActual (0x6064)  | %+11d | %+11d | %+11d | mrad  |\n",
           ecs_et.tx_pdo.PositionActualValue1,
           ecs_et.tx_pdo.PositionActualValue2,
           ecs_et.tx_pdo.PositionActualValue3);
    
    printf("|   -> Converted           | %+11.3f | %+11.3f | %+11.3f | deg   |\n",
           ecs_et.axis_state[0].q * RAD2DEG,
           ecs_et.axis_state[1].q * RAD2DEG,
           ecs_et.axis_state[2].q * RAD2DEG);
    
    // Velocity (raw and converted)
    printf("| VelocityActual (0x606C)  | %+11d | %+11d | %+11d | mrad/s|\n",
           ecs_et.tx_pdo.VelocityActualValue1,
           ecs_et.tx_pdo.VelocityActualValue2,
           ecs_et.tx_pdo.VelocityActualValue3);
    
    printf("|   -> Converted           | %+11.3f | %+11.3f | %+11.3f | deg/s |\n",
           ecs_et.axis_state[0].v * RAD2DEG,
           ecs_et.axis_state[1].v * RAD2DEG,
           ecs_et.axis_state[2].v * RAD2DEG);
    
    // Torque (raw and converted)
    printf("| TorqueActual (0x6077)    | %+11d | %+11d | %+11d | mNm   |\n",
           ecs_et.tx_pdo.TorqueActualValue1,
           ecs_et.tx_pdo.TorqueActualValue2,
           ecs_et.tx_pdo.TorqueActualValue3);
    
    printf("|  -> Converted           ??%+11.4f ??%+11.4f ??%+11.4f ??Nm    ??n",
           ecs_et.axis_state[0].t,
           ecs_et.axis_state[1].t,
           ecs_et.axis_state[2].t);
    
    // Mode of Operation Display
    printf("| ModeOfOpDisplay (0x6061) | %+11d | %+11d | %+11d |  -    |\n",
           ecs_et.tx_pdo.ModesOfOperationDisplay1,
           ecs_et.tx_pdo.ModesOfOperationDisplay2,
           ecs_et.tx_pdo.ModesOfOperationDisplay3);
    
    printf("|  -> Mode Name           ??%s      ??%s      ??%s      ?? -    ??n",
           get_mode_str(ecs_et.tx_pdo.ModesOfOperationDisplay1),
           get_mode_str(ecs_et.tx_pdo.ModesOfOperationDisplay2),
           get_mode_str(ecs_et.tx_pdo.ModesOfOperationDisplay3));
    
    // Kp/Kd Echo (integer values)
    printf("| Kp_echo (0x60FD:1)       |  %10u |  %10u |  %10u |  -    |\n",
           ecs_et.tx_pdo.Kp1_echo,
           ecs_et.tx_pdo.Kp2_echo,
           ecs_et.tx_pdo.Kp3_echo);
    
    printf("|   -> Float value         | %+11.4f | %+11.4f | %+11.4f |  -    |\n",
           ECS_ET_3AXIS_CONTROLLER::uint32_to_float(ecs_et.tx_pdo.Kp1_echo),
           ECS_ET_3AXIS_CONTROLLER::uint32_to_float(ecs_et.tx_pdo.Kp2_echo),
           ECS_ET_3AXIS_CONTROLLER::uint32_to_float(ecs_et.tx_pdo.Kp3_echo));
    
    printf("| Kd_echo (0x60FD:2)       |  %10u |  %10u |  %10u |  -    |\n",
           ecs_et.tx_pdo.Kd1_echo,
           ecs_et.tx_pdo.Kd2_echo,
           ecs_et.tx_pdo.Kd3_echo);
    
    printf("|   -> Float value         | %+11.4f | %+11.4f | %+11.4f |  -    |\n",
           ECS_ET_3AXIS_CONTROLLER::uint32_to_float(ecs_et.tx_pdo.Kd1_echo),
           ECS_ET_3AXIS_CONTROLLER::uint32_to_float(ecs_et.tx_pdo.Kd2_echo),
           ECS_ET_3AXIS_CONTROLLER::uint32_to_float(ecs_et.tx_pdo.Kd3_echo));
    
    printf("+-----------------------------------------------------------------------------+\n");
    printf("\e[0m");  // Reset color
}

void print_rxpdo(void)
{
    printf("\e[33m");  // Yellow
    printf("+-----------------------------------------------------------------------------+\n");
    printf("|                    RxPDO (PC -> Board) - Command Data                       |\n");
    printf("+-----------------------------------------------------------------------------+\n");
    printf("| Field                    |   Motor 1   |   Motor 2   |   Motor 3   | Unit  |\n");
    printf("+--------------------------+-------------+-------------+-------------+-------+\n");
    
    // ControlWord
    printf("| ControlWord (0x6040)     |   0x%04X    |   0x%04X    |   0x%04X    |  -    |\n",
           ecs_et.rx_pdo.ControlWord1,
           ecs_et.rx_pdo.ControlWord2,
           ecs_et.rx_pdo.ControlWord3);
    
    // Target Position (int32, unit: 0.1 mrad, input rad * 10000)
    printf("| TargetPosition (0x607A)  | %+11d | %+11d | %+11d |0.1mrad|\n",
           ecs_et.rx_pdo.TargetPosition1,
           ecs_et.rx_pdo.TargetPosition2,
           ecs_et.rx_pdo.TargetPosition3);
    
    printf("|   -> Converted           | %+11.4f | %+11.4f | %+11.4f | rad   |\n",
           ecs_et.rx_pdo.TargetPosition1 / 10000.0f,
           ecs_et.rx_pdo.TargetPosition2 / 10000.0f,
           ecs_et.rx_pdo.TargetPosition3 / 10000.0f);
    
    // Target Velocity (int32, unit: 0.1 mrad/s, input rad/s * 10000)
    printf("| TargetVelocity (0x60FF)  | %+11d | %+11d | %+11d |0.1mr/s|\n",
           ecs_et.rx_pdo.TargetVelocity1,
           ecs_et.rx_pdo.TargetVelocity2,
           ecs_et.rx_pdo.TargetVelocity3);
    
    printf("|   -> Converted           | %+11.4f | %+11.4f | %+11.4f | rad/s |\n",
           ecs_et.rx_pdo.TargetVelocity1 / 10000.0f,
           ecs_et.rx_pdo.TargetVelocity2 / 10000.0f,
           ecs_et.rx_pdo.TargetVelocity3 / 10000.0f);
    
    // Target Torque (int16, unit: mNm, input Nm * 1000)
    printf("| TargetTorque (0x6071)    | %+11d | %+11d | %+11d | mNm   |\n",
           ecs_et.rx_pdo.TargetTorque1,
           ecs_et.rx_pdo.TargetTorque2,
           ecs_et.rx_pdo.TargetTorque3);
    
    printf("|   -> Converted           | %+11.4f | %+11.4f | %+11.4f | Nm    |\n",
           ecs_et.rx_pdo.TargetTorque1 / 1000.0f,
           ecs_et.rx_pdo.TargetTorque2 / 1000.0f,
           ecs_et.rx_pdo.TargetTorque3 / 1000.0f);
    
    // Mode of Operation
    printf("| ModeOfOperation (0x6060) | %+11d | %+11d | %+11d |  -    |\n",
           ecs_et.rx_pdo.ModesOfOperation1,
           ecs_et.rx_pdo.ModesOfOperation2,
           ecs_et.rx_pdo.ModesOfOperation3);
    
    printf("|   -> Mode Name           | %s      | %s      | %s      |  -    |\n",
           get_mode_str(ecs_et.rx_pdo.ModesOfOperation1),
           get_mode_str(ecs_et.rx_pdo.ModesOfOperation2),
           get_mode_str(ecs_et.rx_pdo.ModesOfOperation3));
    
    // Kp (uint32, integer cast from float, dimensionless)
    printf("| Kp (0x60FE:1)            | %+11u | %+11u | %+11u |  -    |\n",
           ecs_et.rx_pdo.Kp1,
           ecs_et.rx_pdo.Kp2,
           ecs_et.rx_pdo.Kp3);
    
    // Kd (uint32, integer cast from float, dimensionless)
    printf("| Kd (0x60FE:2)            | %+11u | %+11u | %+11u |  -    |\n",
           ecs_et.rx_pdo.Kd1,
           ecs_et.rx_pdo.Kd2,
           ecs_et.rx_pdo.Kd3);
    
    printf("+-----------------------------------------------------------------------------+\n");
    printf("\e[0m");  // Reset color
}

void print_status_bar(void)
{
    printf("\e[32m");  // Green
    printf("+-----------------------------------------------------------------------------+\n");
    printf("| EtherCAT: %s | AL State: %d | Time: %.1fs | Update: %dms |\n",
           ecs_et.ec_slave.state.operational ? "\e[32mOP\e[0m\e[32m " : "\e[31mNOP\e[0m\e[32m",
           ecs_et.ec_slave.state.al_state,
           ecat_master.current_time,
           update_rate_ms);
    printf("| Test Commands: %s | Display: %s                              |\n",
           enable_test_commands ? "\e[33mON \e[0m\e[32m" : "\e[37mOFF\e[0m\e[32m",
           display_mode == 0 ? "BOTH  " : display_mode == 1 ? "TxPDO " : "RxPDO ");
    printf("+-----------------------------------------------------------------------------+\n");
    printf("\e[0m");
}

void print_help(void)
{
    printf("+-----------------------------------------------------------------------------+\n");
    printf("| Commands:                                                                   |\n");
    printf("|  [1] TxPDO only  [2] RxPDO only  [3] Both  |  [+/-] Update rate            |\n");
    printf("|  [e] Enable servo  [d] Disable servo  [r] Fault reset                      |\n");
    printf("|  [t] Toggle test commands  [q] Quit                                        |\n");
    printf("+-----------------------------------------------------------------------------+\n");
}

void print_display(void)
{
    printf("\e[2J\e[H");  // Clear screen
    
    printf("================================================================================\n");
    printf("                    GSA56 PDO Map Real-time Monitor\n");
    printf("================================================================================\n\n");
    
    print_status_bar();
    printf("\n");
    
    if (display_mode == 0 || display_mode == 1)
        print_txpdo();
    
    if (display_mode == 0)
        printf("\n");
    
    if (display_mode == 0 || display_mode == 2)
        print_rxpdo();
    
    printf("\n");
    print_help();
    
    fflush(stdout);
}

/*******************************************************************************
 * Test Command Update
 ******************************************************************************/
void update_test_commands(void)
{
    if (!enable_test_commands)
        return;
    
    for (int i = 0; i < 3; i++)
    {
        if (ecs_et.is_axis_operation_enabled(i))
        {
            ecs_et.update_MIT_Command(
                i,
                test_target_pos[i],
                test_target_vel[i],
                test_target_torque[i],
                test_kp[i],
                test_kd[i]
            );
        }
    }
}

/*******************************************************************************
 * Keyboard Input Handler
 ******************************************************************************/
void process_keyboard_input(void)
{
    if (!kb_hit())
        return;
    
    int ch = getch();
    
    switch (ch)
    {
        // Display mode
        case '1':
            display_mode = 1;
            printf("\n[INFO] Display mode: TxPDO only\n");
            break;
        case '2':
            display_mode = 2;
            printf("\n[INFO] Display mode: RxPDO only\n");
            break;
        case '3':
            display_mode = 0;
            printf("\n[INFO] Display mode: Both\n");
            break;
        
        // Update rate
        case '+':
        case '=':
            if (update_rate_ms < 1000)
                update_rate_ms += 50;
            printf("\n[INFO] Update rate: %d ms\n", update_rate_ms);
            break;
        case '-':
        case '_':
            if (update_rate_ms > 50)
                update_rate_ms -= 50;
            printf("\n[INFO] Update rate: %d ms\n", update_rate_ms);
            break;
        
        // Servo control
        case 'e':
        case 'E':
            printf("\n[CMD] Enabling all servos...\n");
            ecs_et.set_all_servo(true);
            break;
        case 'd':
        case 'D':
            printf("\n[CMD] Disabling all servos...\n");
            ecs_et.set_all_servo(false);
            break;
        case 'r':
        case 'R':
            printf("\n[CMD] Fault reset...\n");
            ecs_et.set_all_servo(false);
            usleep(100000);
            ecs_et.set_all_servo(true);
            break;
        
        // Test commands toggle
        case 't':
        case 'T':
            enable_test_commands = !enable_test_commands;
            if (enable_test_commands)
            {
                // Initialize test commands with current position
                for (int i = 0; i < 3; i++)
                    test_target_pos[i] = ecs_et.axis_state[i].q;
            }
            printf("\n[INFO] Test commands: %s\n", enable_test_commands ? "ON" : "OFF");
            break;
        
        // Quit
        case 'q':
        case 'Q':
            printf("\n[INFO] Quitting...\n");
            run = false;
            break;
        
        default:
            break;
    }
}

/*******************************************************************************
 * Main Function
 ******************************************************************************/
int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    signal(SIGINT, stop_system);
    signal(SIGTERM, stop_system);

    mlockall(MCL_CURRENT | MCL_FUTURE);

    printf("\n");
    printf("================================================================================\n");
    printf("                    GSA56 PDO Map Real-time Monitor\n");
    printf("================================================================================\n\n");

    // Position 0: NRMK IO Module, Position 1: Endtool 3-Axis
    ecat_master.set_first_slave_position(0);

    // Setup NRMK IO Module (position 0) - dummy slave for chain compatibility
    ecs_nrmk_io.setup();
    ecat_master.add_slave(&ecs_nrmk_io.ec_slave);

    // Setup Endtool 3-Axis Controller (position 1)
    ecs_et.setup();
    ecat_master.add_slave(&ecs_et.ec_slave);

    // Setup PDO domain
    ecat_master.setup_pdo_domain();
    
    // Activate master
    if (ecat_master.activate_master() != 0)
    {
        printf("Failed to activate EtherCAT master!\n");
        exit(1);
    }

    // Update PDO pointers
    ecs_et.update_PDO_pointer();

    // Start cyclic PDO process
    ecat_master.start_cyclic_pdo_process();
    usleep(500000);  // Wait for EtherCAT to stabilize

    printf("Starting PDO Monitor...\n");
    printf("Press [h] for help, [q] to quit.\n\n");

    // Main loop
    while (run)
    {
        print_display();
        update_test_commands();
        process_keyboard_input();
        usleep(update_rate_ms * 1000);
    }

    // Cleanup
    printf("\nDisabling all motors...\n");
    ecs_et.set_all_servo(false);
    usleep(500000);

    stop_system();
    
    return 0;
}
