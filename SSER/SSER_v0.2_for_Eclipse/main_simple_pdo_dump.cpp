/**
 * @file main_simple_pdo_dump.cpp
 * @brief Simple PDO Data Dump - Print all PDO values to terminal
 * 
 * This program initializes EtherCAT and continuously prints all TxPDO/RxPDO values
 * in CSV format for easy analysis and debugging.
 * 
 * Build: cmake .. && make
 * Usage: ./PDO_Dump
 * Output: Prints CSV data to terminal (can be redirected to file)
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
#include <math.h>

#include "ECRTObject.h"
#include "ECS-ET-3AxisController.h"
#include "ECS-NRMK-IOModule.h"

/*******************************************************************************
 * Global Variables
 ******************************************************************************/
ECS_NRMK_IOMODULE ecs_nrmk_io;
ECS_ET_3AXIS_CONTROLLER ecs_et;
ECRTMaster ecat_master;

static bool run = true;
static int update_count = 0;

/*******************************************************************************
 * Signal Handler
 ******************************************************************************/
void stop_system(int signum = 0)
{
    (void)signum;
    printf("\n\n[INFO] PDO Dump stopped!\n");
    run = false;
    ecat_master.stop_cyclic_pdo_process();
    usleep(300000);
    exit(0);
}

/*******************************************************************************
 * Print Header
 ******************************************************************************/
void print_header(void)
{
    printf("\n");
    printf("忙式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式忖\n");
    printf("弛                   SSER_v0.2 - PDO Data Monitor                             弛\n");
    printf("戍式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式式扣\n");
    printf("弛 TxPDO (Feedback from Motors)                                                弛\n");
    printf("戍式式式式式式式式式成式式式式式式式式式式式成式式式式式式式式式成式式式式式式式式式成式式式式式式式式成式式式式式式式式式式成式式式式式式式式式式忖\n");
    printf("弛 Motor # 弛 Position  弛 Velocity弛 Torque  弛  Mode  弛 Kp echo  弛 Kd echo  弛\n");
    printf("戍式式式式式式式式式托式式式式式式式式式式式托式式式式式式式式式托式式式式式式式式式托式式式式式式式式托式式式式式式式式式式托式式式式式式式式式式扣\n");
}

/*******************************************************************************
 * Print PDO Data in Table Format
 ******************************************************************************/
void print_csv_data(void)
{
    // TxPDO (Feedback from Motors)
    printf("弛   1     弛 %9ld 弛 %7ld 弛 %7d 弛 %6d 弛 %8u 弛 %8u 弛\n",
        ecs_et.tx_pdo.PositionActualValue1,
        ecs_et.tx_pdo.VelocityActualValue1,
        ecs_et.tx_pdo.TorqueActualValue1,
        ecs_et.tx_pdo.ModesOfOperationDisplay1,
        ecs_et.tx_pdo.Kp1_echo,
        ecs_et.tx_pdo.Kd1_echo);
    
    printf("弛   2     弛 %9ld 弛 %7ld 弛 %7d 弛 %6d 弛 %8u 弛 %8u 弛\n",
        ecs_et.tx_pdo.PositionActualValue2,
        ecs_et.tx_pdo.VelocityActualValue2,
        ecs_et.tx_pdo.TorqueActualValue2,
        ecs_et.tx_pdo.ModesOfOperationDisplay2,
        ecs_et.tx_pdo.Kp2_echo,
        ecs_et.tx_pdo.Kd2_echo);
    
    printf("弛   3     弛 %9ld 弛 %7ld 弛 %7d 弛 %6d 弛 %8u 弛 %8u 弛\n",
        ecs_et.tx_pdo.PositionActualValue3,
        ecs_et.tx_pdo.VelocityActualValue3,
        ecs_et.tx_pdo.TorqueActualValue3,
        ecs_et.tx_pdo.ModesOfOperationDisplay3,
        ecs_et.tx_pdo.Kp3_echo,
        ecs_et.tx_pdo.Kd3_echo);
    
    printf("戍式式式式式式式式式托式式式式式式式式式式式托式式式式式式式式式托式式式式式式式式式托式式式式式式式式托式式式式式式式式式式托式式式式式式式式式式扣\n");
    printf("弛 RxPDO (Commands to Motors)                                               弛\n");
    printf("戍式式式式式式式式式成式式式式式式式式式式式成式式式式式式式式式成式式式式式式式式式成式式式式式式式式成式式式式式式式式式式成式式式式式式式式式式扣\n");
    printf("弛 Motor # 弛 Position  弛 Velocity弛 Torque  弛  Mode  弛 Kp       弛 Kd       弛\n");
    printf("戍式式式式式式式式式托式式式式式式式式式式式托式式式式式式式式式托式式式式式式式式式托式式式式式式式式托式式式式式式式式式式托式式式式式式式式式式扣\n");

    printf("弛   1     弛 %9ld 弛 %7ld 弛 %7d 弛 %6d 弛 %8u 弛 %8u 弛\n",
        ecs_et.rx_pdo.TargetPosition1,
        ecs_et.rx_pdo.TargetVelocity1,
        ecs_et.rx_pdo.TargetTorque1,
        ecs_et.rx_pdo.ModesOfOperation1,
        ecs_et.rx_pdo.Kp1,
        ecs_et.rx_pdo.Kd1);
    
    printf("弛   2     弛 %9ld 弛 %7ld 弛 %7d 弛 %6d 弛 %8u 弛 %8u 弛\n",
        ecs_et.rx_pdo.TargetPosition2,
        ecs_et.rx_pdo.TargetVelocity2,
        ecs_et.rx_pdo.TargetTorque2,
        ecs_et.rx_pdo.ModesOfOperation2,
        ecs_et.rx_pdo.Kp2,
        ecs_et.rx_pdo.Kd2);
    
    printf("弛   3     弛 %9ld 弛 %7ld 弛 %7d 弛 %6d 弛 %8u 弛 %8u 弛\n",
        ecs_et.rx_pdo.TargetPosition3,
        ecs_et.rx_pdo.TargetVelocity3,
        ecs_et.rx_pdo.TargetTorque3,
        ecs_et.rx_pdo.ModesOfOperation3,
        ecs_et.rx_pdo.Kp3,
        ecs_et.rx_pdo.Kd3);
    
    printf("戌式式式式式式式式式扛式式式式式式式式式式式扛式式式式式式式式式扛式式式式式式式式式扛式式式式式式式式扛式式式式式式式式式式扛式式式式式式式式式式戎\n\n");
    fflush(stdout);  // Ensure output is printed immediately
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
    printf("                    SSER_v0.2 - Simple PDO Data Dump\n");
    printf("================================================================================\n\n");

    // Position 0: NRMK IO Module, Position 1: Endtool 3-Axis
    ecat_master.set_first_slave_position(0);

    // Setup NRMK IO Module (position 0)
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

    printf("Starting PDO Data Monitor...\n");
    printf("Press Ctrl+C to stop.\n");

    // Print header
    print_header();

    // Main loop - continuously print PDO data
    while (run)
    {
        print_csv_data();
        usleep(500000);  // 500ms update rate for better readability
    }

    // Cleanup
    printf("\nDisabling all motors...\n");
    ecs_et.set_all_servo(false);
    usleep(500000);

    stop_system();
    
    return 0;
}
