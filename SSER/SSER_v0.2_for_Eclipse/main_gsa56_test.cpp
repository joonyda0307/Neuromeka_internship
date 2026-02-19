// GSA56 CiA402 State Machine Test
// Full CiA402 state transition test with manual ControlWord control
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

// EtherCAT
#include "ECRTObject.h"
// EC Slave
#include "ECS-ET-3AxisController.h"
#include "ECS-NRMK-IOModule.h"

#ifndef PI
#define PI (3.14159265359)
#endif

#define RAD2DEG 57.2957795131

ECS_NRMK_IOMODULE ecs_nrmk_io;  // Dummy slave for NRMK IO Module (position 0)
ECS_ET_3AXIS_CONTROLLER ecs_et; // Endtool 3-Axis Controller (position 1)
ECRTMaster ecat_master;

static bool run = true;
static int selected_axis = 0;  // 0=All, 1=Axis1, 2=Axis2, 3=Axis3
static bool manual_mode = false;  // true=Manual CW control, false=Auto state machine

/*******************************************************************************
 * CiA402 ControlWord Commands
 * 
 * ControlWord bit structure:
 *   Bit 0: Switch On
 *   Bit 1: Enable Voltage
 *   Bit 2: Quick Stop (active low - 0=Quick Stop)
 *   Bit 3: Enable Operation
 *   Bit 7: Fault Reset (rising edge)
 ******************************************************************************/
#define CW_SHUTDOWN          0x0006  // xxxx xxxx 0xxx 0110 -> Ready to Switch On
#define CW_SWITCH_ON         0x0007  // xxxx xxxx 0xxx 0111 -> Switched On
#define CW_ENABLE_OP         0x000F  // xxxx xxxx 0xxx 1111 -> Operation Enabled
#define CW_DISABLE_VOLTAGE   0x0000  // xxxx xxxx 0xxx xx0x -> Switch On Disabled
#define CW_QUICK_STOP        0x0002  // xxxx xxxx 0xxx x01x -> Quick Stop Active
#define CW_DISABLE_OP        0x0007  // xxxx xxxx 0xxx 0111 -> Switched On (from OP)
#define CW_FAULT_RESET       0x0080  // xxxx xxxx 1xxx xxxx -> Fault Reset

// Manual ControlWord now stored in ecs_et.manual_controlword
// Accessor macro for convenience
#define manual_controlword ecs_et.manual_controlword

typedef struct
{
    float q;
    float v;
    float t;
    float kp;
    float kd;
} MIT_Command;

// Pre-set command values (rad, rad/s, Nm)
static MIT_Command cmd_preset[3] = {
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};

static bool cmd_initialized[3] = {false, false, false};
static float base_q[3] = {0.0f, 0.0f, 0.0f};

// Signal handler for CTRL+C
void stop_system(int signum = 0)
{
    (void)signum;
    printf("\n\e[31;1mGSA56 test stopped!\e[0m\n");
    ecat_master.stop_cyclic_pdo_process();
    usleep(300000);
    exit(1);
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
 * CiA402 State Names (Long)
 ******************************************************************************/
const char* get_state_str_long(CiA402State_t state)
{
    switch(state) {
        case CIA402_NOT_READY_TO_SWITCH_ON: return "Not Ready to Switch On";
        case CIA402_SWITCH_ON_DISABLED:     return "Switch On Disabled    ";
        case CIA402_READY_TO_SWITCH_ON:     return "Ready to Switch On    ";
        case CIA402_SWITCHED_ON:            return "Switched On           ";
        case CIA402_OPERATION_ENABLED:      return "Operation Enabled     ";
        case CIA402_QUICK_STOP_ACTIVE:      return "Quick Stop Active     ";
        case CIA402_FAULT_REACTION_ACTIVE:  return "Fault Reaction Active ";
        case CIA402_FAULT:                  return "Fault                 ";
        default:                            return "Unknown               ";
    }
}

/*******************************************************************************
 * CiA402 State Names (Short)
 ******************************************************************************/
const char* get_state_str_short(CiA402State_t state)
{
    switch(state) {
        case CIA402_NOT_READY_TO_SWITCH_ON: return "NRD";
        case CIA402_SWITCH_ON_DISABLED:     return "DIS";
        case CIA402_READY_TO_SWITCH_ON:     return "RDY";
        case CIA402_SWITCHED_ON:            return "SON";
        case CIA402_OPERATION_ENABLED:      return "OP ";
        case CIA402_QUICK_STOP_ACTIVE:      return "QST";
        case CIA402_FAULT_REACTION_ACTIVE:  return "FRC";
        case CIA402_FAULT:                  return "FLT";
        default:                            return "---";
    }
}

/*******************************************************************************
 * Display Functions
 ******************************************************************************/
void print_header(void)
{
    printf("\e[2J\e[H");  // Clear screen
    printf("================================================================================\n");
    printf("                    GSA56 CiA402 State Machine Test\n");
    printf("================================================================================\n");
    printf("\n");
    printf("  Mode: %s     Selected: %s\n", 
           manual_mode ? "\e[33mMANUAL\e[0m" : "\e[32mAUTO\e[0m",
           selected_axis == 0 ? "ALL" : 
           selected_axis == 1 ? "Axis1" :
           selected_axis == 2 ? "Axis2" : "Axis3");
    printf("\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("  CiA402 State Diagram:\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("                    +------------------+\n");
    printf("                    | Not Ready to     |  (Initial state after power-on)\n");
    printf("                    | Switch On (NRD)  |\n");
    printf("                    +--------+---------+\n");
    printf("                             | (automatic)\n");
    printf("                             v\n");
    printf("                    +------------------+\n");
    printf("              +---->| Switch On        |<----+  \n");
    printf("              |     | Disabled (DIS)   |     |\n");
    printf("              |     +--------+---------+     |\n");
    printf("              |              | [2] Shutdown  |\n");
    printf("              |              v               | [7,9,10,12] Disable Voltage\n");
    printf("              |     +------------------+     |\n");
    printf("              |     | Ready to         |     |\n");
    printf("              |     | Switch On (RDY)  |-----+\n");
    printf("              |     +--------+---------+     |\n");
    printf("              |              | [3] Switch On |\n");
    printf("              |              v               |\n");
    printf("              |     +------------------+     |\n");
    printf("              |     | Switched On      |-----+\n");
    printf("              |     | (SON)            |\n");
    printf("              |     +--------+---------+\n");
    printf("              |              | [4] Enable Operation\n");
    printf("              |              v\n");
    printf("     [15]     |     +------------------+\n");
    printf("  Fault Reset |     | Operation        |<---+ [16] Enable Operation\n");
    printf("              |     | Enabled (OP)     |    |\n");
    printf("              |     +--------+---------+    |\n");
    printf("              |              | [11] Quick Stop\n");
    printf("              |              v              |\n");
    printf("              |     +------------------+    |\n");
    printf("              |     | Quick Stop       |----+\n");
    printf("              |     | Active (QST)     |\n");
    printf("              |     +------------------+\n");
    printf("              |\n");
    printf("              |     +------------------+\n");
    printf("              +-----| Fault (FLT)      |<---- (from any state on fault)\n");
    printf("                    +------------------+\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("\n");
}

void print_status(void)
{
    printf("\e[45;0H");  // Move cursor to line 45
    printf("--------------------------------------------------------------------------------\n");
    printf("  Current Status:\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("  Axis | State                  | StatusWord | ControlWord | Pos(deg) | Torque(Nm)\n");
    printf("  -----+------------------------+------------+-------------+----------+--------\n");
    
    for (int i = 0; i < 3; i++)
    {
        CiA402State_t state = ecs_et.get_axis_cia402_state(i);
        uint16_t sw = (i == 0) ? ecs_et.tx_pdo.StatusWord1 :
                      (i == 1) ? ecs_et.tx_pdo.StatusWord2 : ecs_et.tx_pdo.StatusWord3;
        uint16_t cw = manual_mode ? manual_controlword[i] : ecs_et.axis_cia402[i].controlword;
        
        // Highlight selected axis
        if (selected_axis == 0 || selected_axis == i + 1)
            printf("\e[1m");  // Bold
        
        printf("    %d  | %s | 0x%04X     | 0x%04X      | %8.2f | %6.3f\n",
               i + 1,
               get_state_str_long(state),
               sw, cw,
               ecs_et.axis_state[i].q * RAD2DEG,
            //    ecs_et.axis_state[i].q * 1000,
               ecs_et.axis_state[i].t);
        
        if (selected_axis == 0 || selected_axis == i + 1)
            printf("\e[0m");  // Reset
    }
    
    printf("--------------------------------------------------------------------------------\n");
    printf("  Time: %.1f s\n", ecat_master.current_time);
    printf("--------------------------------------------------------------------------------\n");
}

void print_commands(void)
{
    printf("\e[56;0H");  // Move cursor to line 56
    printf("================================================================================\n");
    printf("  Commands:\n");
    printf("================================================================================\n");
    if (manual_mode)
    {
        printf("  [Manual Mode - Direct ControlWord Control]\n");
        printf("  ------------------------------------------\n");
        printf("  [1] Shutdown      (0x0006) -> Ready to Switch On\n");
        printf("  [2] Switch On     (0x0007) -> Switched On\n");
        printf("  [3] Enable Op     (0x000F) -> Operation Enabled\n");
        printf("  [4] Disable Op    (0x0007) -> Switched On\n");
        printf("  [5] Disable Volt  (0x0000) -> Switch On Disabled\n");
        printf("  [6] Quick Stop    (0x0002) -> Quick Stop Active\n");
        printf("  [7] Fault Reset   (0x0080) -> Clear Fault\n");
        printf("  ------------------------------------------\n");
        printf("  [a] Select All    [z/x/c] Select Axis 1/2/3\n");
        printf("  [m] Switch to AUTO mode\n");
    }
    else
    {
        printf("  [Auto Mode - State Machine Control]\n");
        printf("  ------------------------------------------\n");
        printf("  [e] Enable All    [d] Disable All    [f] Fault Reset\n");
        printf("  [z] Toggle Axis1  [x] Toggle Axis2   [c] Toggle Axis3\n");
        printf("  ------------------------------------------\n");
        printf("  [a] Select All    [z/x/c] Select Axis 1/2/3\n");
        printf("  [m] Switch to MANUAL mode\n");
    }
    printf("  [q] Quit\n");
    printf("================================================================================\n");
    fflush(stdout);
}

/*******************************************************************************
 * Manual ControlWord Control
 ******************************************************************************/
void set_manual_controlword(uint16_t cw)
{
    if (selected_axis == 0)
    {
        for (int i = 0; i < 3; i++)
            manual_controlword[i] = cw;
        printf("\n[MANUAL] All axes: CW = 0x%04X\n", cw);
    }
    else
    {
        manual_controlword[selected_axis - 1] = cw;
        printf("\n[MANUAL] Axis %d: CW = 0x%04X\n", selected_axis, cw);
    }
}

// apply_manual_controlword() removed - manual_controlword is now directly
// accessed by ECS_ET_3AXIS_CONTROLLER::encode_pdo_rx_data() when manual_controlword_mode=true

/*******************************************************************************
 * Update Commands
 ******************************************************************************/
void update_gsa56_commands(void)
{
    for (int i = 0; i < 3; i++)
    {
        // Only send commands when axis is in OPERATION_ENABLED state
        if (!ecs_et.is_axis_operation_enabled(i))
            continue;

        if (!cmd_initialized[i])
        {
            base_q[i] = ecs_et.axis_state[i].q;
            cmd_initialized[i] = true;
        }

        ecs_et.update_MIT_Command(
            i,
            base_q[i] + cmd_preset[i].q,
            cmd_preset[i].v,
            cmd_preset[i].t,
            cmd_preset[i].kp,
            cmd_preset[i].kd
        );
    }
}

/*******************************************************************************
 * Main
 ******************************************************************************/
int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    signal(SIGINT, stop_system);
    signal(SIGTERM, stop_system);

    mlockall(MCL_CURRENT | MCL_FUTURE);

    // Position 0: NRMK IO Module, Position 1: Endtool 3-Axis
    ecat_master.set_first_slave_position(0);

    // Setup NRMK IO Module (position 0) - dummy slave for chain compatibility
    ecs_nrmk_io.setup();
    ecat_master.add_slave(&ecs_nrmk_io.ec_slave);

    // Setup Endtool 3-Axis Controller (position 1)
    ecs_et.setup();
    ecat_master.add_slave(&ecs_et.ec_slave);

    ecat_master.setup_pdo_domain();
    if (ecat_master.activate_master() != 0)
    {
        exit(1);
    }

    ecs_et.update_PDO_pointer();

    ecat_master.start_cyclic_pdo_process();
    usleep(500000);  // Wait for slave to reach OP state

    print_header();
    print_commands();

    while (run)
    {
        print_status();
        
        // Update MIT commands (sends position/velocity/torque when in OP state)
        update_gsa56_commands();
        
        // Note: In manual mode, ecs_et.manual_controlword[] is directly used by
        // encode_pdo_rx_data() in PDO callback - no need to call apply_manual_controlword()

        if (kb_hit())
        {
            int ch = getch();
            
            // Mode switch
            if (ch == 'm' || ch == 'M')
            {
                manual_mode = !manual_mode;
                ecs_et.manual_controlword_mode = manual_mode;  // Set flag in driver
                if (manual_mode)
                {
                    // Copy current controlwords to manual
                    for (int i = 0; i < 3; i++)
                        manual_controlword[i] = ecs_et.axis_cia402[i].controlword;
                    printf("\n[MODE] Switched to MANUAL mode - Direct ControlWord control\n");
                }
                else
                {
                    printf("\n[MODE] Switched to AUTO mode - State machine control\n");
                }
                print_header();
                print_commands();
                continue;
            }
            
            // Axis selection
            if (ch == 'a' || ch == 'A') { selected_axis = 0; print_header(); print_commands(); continue; }
            
            // Quit
            if (ch == 'q' || ch == 'Q') { run = false; continue; }
            
            if (manual_mode)
            {
                // Manual mode commands
                switch (ch)
                {
                    case '1': set_manual_controlword(CW_SHUTDOWN); break;
                    case '2': set_manual_controlword(CW_SWITCH_ON); break;
                    case '3': set_manual_controlword(CW_ENABLE_OP); break;
                    case '4': set_manual_controlword(CW_DISABLE_OP); break;
                    case '5': set_manual_controlword(CW_DISABLE_VOLTAGE); break;
                    case '6': set_manual_controlword(CW_QUICK_STOP); break;
                    case '7': set_manual_controlword(CW_FAULT_RESET); break;
                    case 'z': case 'Z': selected_axis = 1; print_header(); print_commands(); break;
                    case 'x': case 'X': selected_axis = 2; print_header(); print_commands(); break;
                    case 'c': case 'C': selected_axis = 3; print_header(); print_commands(); break;
                }
            }
            else
            {
                // Auto mode commands
                switch (ch)
                {
                    case 'e': case 'E':
                        printf("\n[AUTO] Enabling all axes...\n");
                        ecs_et.set_all_servo(true);
                        for (int i = 0; i < 3; i++) cmd_initialized[i] = false;
                        break;
                    
                    case 'd': case 'D':
                        printf("\n[AUTO] Disabling all axes...\n");
                        ecs_et.set_all_servo(false);
                        for (int i = 0; i < 3; i++) cmd_initialized[i] = false;
                        break;
                    
                    case 'f': case 'F':
                        printf("\n[AUTO] Fault reset...\n");
                        ecs_et.set_all_servo(false);
                        usleep(100000);
                        ecs_et.set_all_servo(true);
                        for (int i = 0; i < 3; i++) cmd_initialized[i] = false;
                        break;
                    
                    case 'z': case 'Z':
                        {
                            bool current = ecs_et.axis_servo_on[0];
                            ecs_et.set_axis_servo(0, !current);
                            cmd_initialized[0] = false;
                            selected_axis = 1;
                            print_header();
                            print_commands();
                        }
                        break;
                    
                    case 'x': case 'X':
                        {
                            bool current = ecs_et.axis_servo_on[1];
                            ecs_et.set_axis_servo(1, !current);
                            cmd_initialized[1] = false;
                            selected_axis = 2;
                            print_header();
                            print_commands();
                        }
                        break;
                    
                    case 'c': case 'C':
                        {
                            bool current = ecs_et.axis_servo_on[2];
                            ecs_et.set_axis_servo(2, !current);
                            cmd_initialized[2] = false;
                            selected_axis = 3;
                            print_header();
                            print_commands();
                        }
                        break;
                }
            }
        }
        usleep(50000);
    }

    stop_system();
    return 0;
}
