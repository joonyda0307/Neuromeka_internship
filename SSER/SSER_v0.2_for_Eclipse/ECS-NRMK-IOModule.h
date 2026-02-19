/**
 * @file ECS-NRMK-IOModule.h
 * @brief NRMK IO Module - Dummy slave for EtherCAT chain compatibility
 * 
 * This slave is registered to allow the EtherCAT master to transition
 * all slaves to OP state. PDO data is not actively used.
 * 
 * Vendor ID: 0x089A (Neuromeka)
 * Product Code: 0x40000000
 * 
 * PDO Structure:
 *   - RxPDO 0x1610: 20 entries, 25 bytes (PC -> Board)
 *   - TxPDO 0x1A10: 25 entries, 33 bytes (Board -> PC)
 */

#ifndef ECS_NRMK_IOMODULE_H
#define ECS_NRMK_IOMODULE_H

#include "ECRTObject.h"

class ECS_NRMK_IOMODULE
{
public:
    ECRTSlave ec_slave;
    ECRTSlave::SETUP_DATA slave_setup_data;

    void setup(void);

private:
    Callback_ECRT_Master slave_pdo_callback;
    void pdo_callback(void* master) { (void)master; }  // Empty callback - no processing needed
};

#endif // ECS_NRMK_IOMODULE_H
