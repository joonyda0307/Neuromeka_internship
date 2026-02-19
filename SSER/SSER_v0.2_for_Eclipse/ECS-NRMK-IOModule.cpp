/**
 * @file ECS-NRMK-IOModule.cpp
 * @brief NRMK IO Module - Dummy slave implementation
 */

#include "ECS-NRMK-IOModule.h"

/*******************************************************************************
 * PDO Entry Definitions
 * Format: {Index, SubIndex, BitSize}
 ******************************************************************************/
static ec_pdo_entry_info_t NRMK_IO_pdo_entries[] = {
    /* ==================== RxPDO 0x1610 (PC -> Board) - 25 bytes ==================== */
    {0x7100, 0x01, 8},    /*  0: ControlCode */
    {0x7100, 0x02, 8},    /*  1: DO_5V */
    {0x7100, 0x03, 8},    /*  2: TO */
    {0x7100, 0x04, 8},    /*  3: DO */
    {0x7100, 0x05, 16},   /*  4: AO1 */
    {0x7100, 0x06, 16},   /*  5: AO2 */
    {0x7100, 0x07, 32},   /*  6: FT_ConfigParam */
    {0x7100, 0x08, 8},    /*  7: RS485_ConfigParam */
    {0x7100, 0x09, 8},    /*  8: RS485_CMD */
    {0x7100, 0x0A, 8},    /*  9: RS485_Tx_Cnt */
    {0x7100, 0x0B, 8},    /* 10: RS485_Tx_D0 */
    {0x7100, 0x0C, 8},    /* 11: RS485_Tx_D1 */
    {0x7100, 0x0D, 8},    /* 12: RS485_Tx_D2 */
    {0x7100, 0x0E, 8},    /* 13: RS485_Tx_D3 */
    {0x7100, 0x0F, 8},    /* 14: RS485_Tx_D4 */
    {0x7100, 0x10, 8},    /* 15: RS485_Tx_D5 */
    {0x7100, 0x11, 8},    /* 16: RS485_Tx_D6 */
    {0x7100, 0x12, 8},    /* 17: RS485_Tx_D7 */
    {0x7100, 0x13, 8},    /* 18: RS485_Tx_D8 */
    {0x7100, 0x14, 8},    /* 19: RS485_Tx_D9 */

    /* ==================== TxPDO 0x1A10 (Board -> PC) - 33 bytes ==================== */
    {0x6100, 0x01, 8},    /* 20: StatusCode */
    {0x6100, 0x02, 8},    /* 21: DI_5V */
    {0x6100, 0x03, 8},    /* 22: DI1 */
    {0x6100, 0x04, 8},    /* 23: DI2 */
    {0x6100, 0x05, 16},   /* 24: AI1 */
    {0x6100, 0x06, 16},   /* 25: AI2 */
    {0x6100, 0x07, 16},   /* 26: FT_Raw_Fx */
    {0x6100, 0x08, 16},   /* 27: FT_Raw_Fy */
    {0x6100, 0x09, 16},   /* 28: FT_Raw_Fz */
    {0x6100, 0x0A, 16},   /* 29: FT_Raw_Tx */
    {0x6100, 0x0B, 16},   /* 30: FT_Raw_Ty */
    {0x6100, 0x0C, 16},   /* 31: FT_Raw_Tz */
    {0x6100, 0x0D, 8},    /* 32: FT_OverloadStatus */
    {0x6100, 0x0E, 8},    /* 33: FT_ErrorFlag */
    {0x6100, 0x0F, 8},    /* 34: RS485_Rx_Cnt */
    {0x6100, 0x10, 8},    /* 35: RS485_Rx_D0 */
    {0x6100, 0x11, 8},    /* 36: RS485_Rx_D1 */
    {0x6100, 0x12, 8},    /* 37: RS485_Rx_D2 */
    {0x6100, 0x13, 8},    /* 38: RS485_Rx_D3 */
    {0x6100, 0x14, 8},    /* 39: RS485_Rx_D4 */
    {0x6100, 0x15, 8},    /* 40: RS485_Rx_D5 */
    {0x6100, 0x16, 8},    /* 41: RS485_Rx_D6 */
    {0x6100, 0x17, 8},    /* 42: RS485_Rx_D7 */
    {0x6100, 0x18, 8},    /* 43: RS485_Rx_D8 */
    {0x6100, 0x19, 8},    /* 44: RS485_Rx_D9 */
};

/*******************************************************************************
 * PDO Mapping Definitions
 ******************************************************************************/
static ec_pdo_info_t NRMK_IO_pdos[] = {
    {0x1610, 20, NRMK_IO_pdo_entries + 0},   /* RxPDO: 20 entries, 25 bytes */
    {0x1A10, 25, NRMK_IO_pdo_entries + 20},  /* TxPDO: 25 entries, 33 bytes */
};

/*******************************************************************************
 * Sync Manager Configuration
 ******************************************************************************/
static ec_sync_info_t NRMK_IO_syncs[] = {
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},                    /* SM0: MBoxOut */
    {1, EC_DIR_INPUT,  0, NULL, EC_WD_DISABLE},                    /* SM1: MBoxIn */
    {2, EC_DIR_OUTPUT, 1, NRMK_IO_pdos + 0, EC_WD_ENABLE},         /* SM2: RxPDO */
    {3, EC_DIR_INPUT,  1, NRMK_IO_pdos + 1, EC_WD_DISABLE},        /* SM3: TxPDO */
    {0xFF}                                                          /* End marker */
};

/*******************************************************************************
 * Slave Information
 ******************************************************************************/
static EC_SLAVE_INFO slave_info(
    0x089A,           /* Vendor ID: Neuromeka */
    0x40000000,       /* Product Code: NRMK IO Module */
    45,               /* Total PDO entries: 20 Rx + 25 Tx */
    25,               /* RxPDO size: 25 bytes */
    33,               /* TxPDO size: 33 bytes */
    NRMK_IO_pdo_entries);

void ECS_NRMK_IOMODULE::setup(void)
{
    // Prepare slave setup data
    slave_setup_data.vendor_id = slave_info.vendor_id;
    slave_setup_data.product_code = slave_info.product_code;
    slave_setup_data.pdo_entry_info = slave_info.pdo_entries;
    slave_setup_data.pdo_entry_count = slave_info.num_of_pdo_entries;
    slave_setup_data.rx_pdo_data_size = slave_info.rx_pdo_data_size;
    slave_setup_data.tx_pdo_data_size = slave_info.tx_pdo_data_size;
    slave_setup_data.pdo_data_size = slave_info.rx_pdo_data_size + slave_info.tx_pdo_data_size;
    
    // Use slave's default PDO mapping (v0.1 compatible)
    // slave_setup_data.sync_info = NRMK_IO_syncs;  // Enable when explicit PDO config needed
    slave_setup_data.sync_info = NULL;
    slave_setup_data.dc_sync_enabled = false;

    // Initialize slave setup data
    ec_slave.init_setup_data(slave_setup_data);

    // Set empty callback (no processing needed for dummy slave)
    slave_pdo_callback = [this](void* master) { pdo_callback(master); };
    ec_slave.set_callback_pdo_process(slave_pdo_callback);
}
