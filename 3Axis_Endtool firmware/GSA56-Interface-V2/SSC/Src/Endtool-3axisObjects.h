/*
* This source file is part of the EtherCAT Slave Stack Code licensed by Beckhoff Automation GmbH & Co KG, 33415 Verl, Germany.
* The corresponding license agreement applies. This hint shall not be removed.
*/

/**
* \addtogroup Endtool-3axis Endtool-3axis
* @{
*/

/**
\file Endtool-3axisObjects
\author ET9300Utilities.ApplicationHandler (Version 1.5.0.0) | EthercatSSC@beckhoff.com

\brief Endtool-3axis specific objects<br>
\brief NOTE : This file will be overwritten if a new object dictionary is generated!<br>
*/

#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
#define PROTO
#else
#define PROTO extern
#endif
/******************************************************************************
*                    Object 0x1600 : RxPDO process data mapping
******************************************************************************/
/**
* \addtogroup 0x1600 0x1600 | RxPDO process data mapping
* @{
* \brief Object 0x1600 (RxPDO process data mapping) definition
*/
#ifdef _OBJD_
/**
* \brief Object entry descriptions<br>
* <br>
* SubIndex 0<br>
* SubIndex 1 - Reference to 0x7000.1<br>
* SubIndex 2 - Reference to 0x7000.2<br>
* SubIndex 3 - Reference to 0x7000.3<br>
* SubIndex 4 - Reference to 0x7000.4<br>
* SubIndex 5 - Reference to 0x7000.5<br>
* SubIndex 6 - Reference to 0x7000.6<br>
* SubIndex 7 - Reference to 0x7000.7<br>
* SubIndex 8 - Reference to 0x7000.8<br>
* SubIndex 9 - Reference to 0x7000.9<br>
* SubIndex 10 - Reference to 0x7000.10<br>
* SubIndex 11 - Reference to 0x7000.11<br>
* SubIndex 12 - Reference to 0x7000.12<br>
* SubIndex 13 - Reference to 0x7000.13<br>
* SubIndex 14 - Reference to 0x7000.14<br>
* SubIndex 15 - Reference to 0x7000.15<br>
* SubIndex 16 - Reference to 0x7000.16<br>
* SubIndex 17 - Reference to 0x7000.17<br>
* SubIndex 18 - Reference to 0x7000.18<br>
* SubIndex 19 - Reference to 0x7000.19<br>
* SubIndex 20 - Reference to 0x7000.20<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1600[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex1 - Reference to 0x7000.1 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex2 - Reference to 0x7000.2 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex3 - Reference to 0x7000.3 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex4 - Reference to 0x7000.4 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex5 - Reference to 0x7000.5 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex6 - Reference to 0x7000.6 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex7 - Reference to 0x7000.7 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex8 - Reference to 0x7000.8 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex9 - Reference to 0x7000.9 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex10 - Reference to 0x7000.10 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex11 - Reference to 0x7000.11 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex12 - Reference to 0x7000.12 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex13 - Reference to 0x7000.13 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex14 - Reference to 0x7000.14 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex15 - Reference to 0x7000.15 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex16 - Reference to 0x7000.16 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex17 - Reference to 0x7000.17 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex18 - Reference to 0x7000.18 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex19 - Reference to 0x7000.19 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }}; /* Subindex20 - Reference to 0x7000.20 */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x1600[] = "RxPDO process data mapping\000"
"SubIndex 001\000"
"SubIndex 002\000"
"SubIndex 003\000"
"SubIndex 004\000"
"SubIndex 005\000"
"SubIndex 006\000"
"SubIndex 007\000"
"SubIndex 008\000"
"SubIndex 009\000"
"SubIndex 010\000"
"SubIndex 011\000"
"SubIndex 012\000"
"SubIndex 013\000"
"SubIndex 014\000"
"SubIndex 015\000"
"SubIndex 016\000"
"SubIndex 017\000"
"SubIndex 018\000"
"SubIndex 019\000"
"SubIndex 020\000\377";
#endif //#ifdef _OBJD_

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 SI1; /* Subindex1 - Reference to 0x7000.1 */
UINT32 SI2; /* Subindex2 - Reference to 0x7000.2 */
UINT32 SI3; /* Subindex3 - Reference to 0x7000.3 */
UINT32 SI4; /* Subindex4 - Reference to 0x7000.4 */
UINT32 SI5; /* Subindex5 - Reference to 0x7000.5 */
UINT32 SI6; /* Subindex6 - Reference to 0x7000.6 */
UINT32 SI7; /* Subindex7 - Reference to 0x7000.7 */
UINT32 SI8; /* Subindex8 - Reference to 0x7000.8 */
UINT32 SI9; /* Subindex9 - Reference to 0x7000.9 */
UINT32 SI10; /* Subindex10 - Reference to 0x7000.10 */
UINT32 SI11; /* Subindex11 - Reference to 0x7000.11 */
UINT32 SI12; /* Subindex12 - Reference to 0x7000.12 */
UINT32 SI13; /* Subindex13 - Reference to 0x7000.13 */
UINT32 SI14; /* Subindex14 - Reference to 0x7000.14 */
UINT32 SI15; /* Subindex15 - Reference to 0x7000.15 */
UINT32 SI16; /* Subindex16 - Reference to 0x7000.16 */
UINT32 SI17; /* Subindex17 - Reference to 0x7000.17 */
UINT32 SI18; /* Subindex18 - Reference to 0x7000.18 */
UINT32 SI19; /* Subindex19 - Reference to 0x7000.19 */
UINT32 SI20; /* Subindex20 - Reference to 0x7000.20 */
} OBJ_STRUCT_PACKED_END
TOBJ1600;
#endif //#ifndef _ENDTOOL3AXIS_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1600 RxPDOProcessDataMapping0x1600
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={20,0x70000110,0x70000220,0x70000320,0x70000420,0x70000520,0x70000620,0x70000710,0x70000820,0x70000920,0x70000A20,0x70000B20,0x70000C20,0x70000D10,0x70000E20,0x70000F20,0x70001020,0x70001120,0x70001220,0x70001310,0x70001420}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x1A00 : TxPDO process data mapping
******************************************************************************/
/**
* \addtogroup 0x1A00 0x1A00 | TxPDO process data mapping
* @{
* \brief Object 0x1A00 (TxPDO process data mapping) definition
*/
#ifdef _OBJD_
/**
* \brief Object entry descriptions<br>
* <br>
* SubIndex 0<br>
* SubIndex 1 - Reference to 0x6000.1<br>
* SubIndex 2 - Reference to 0x6000.2<br>
* SubIndex 3 - Reference to 0x6000.3<br>
* SubIndex 4 - Reference to 0x6000.4<br>
* SubIndex 5 - Reference to 0x6000.5<br>
* SubIndex 6 - Reference to 0x6000.6<br>
* SubIndex 7 - Reference to 0x6000.7<br>
* SubIndex 8 - Reference to 0x6000.8<br>
* SubIndex 9 - Reference to 0x6000.9<br>
* SubIndex 10 - Reference to 0x6000.10<br>
* SubIndex 11 - Reference to 0x6000.11<br>
* SubIndex 12 - Reference to 0x6000.12<br>
* SubIndex 13 - Reference to 0x6000.13<br>
* SubIndex 14 - Reference to 0x6000.14<br>
* SubIndex 15 - Reference to 0x6000.15<br>
* SubIndex 16 - Reference to 0x6000.16<br>
* SubIndex 17 - Reference to 0x6000.17<br>
* SubIndex 18 - Reference to 0x6000.18<br>
* SubIndex 19 - Reference to 0x6000.19<br>
* SubIndex 20 - Reference to 0x6000.20<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1A00[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex1 - Reference to 0x6000.1 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex2 - Reference to 0x6000.2 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex3 - Reference to 0x6000.3 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex4 - Reference to 0x6000.4 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex5 - Reference to 0x6000.5 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex6 - Reference to 0x6000.6 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex7 - Reference to 0x6000.7 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex8 - Reference to 0x6000.8 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex9 - Reference to 0x6000.9 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex10 - Reference to 0x6000.10 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex11 - Reference to 0x6000.11 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex12 - Reference to 0x6000.12 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex13 - Reference to 0x6000.13 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex14 - Reference to 0x6000.14 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex15 - Reference to 0x6000.15 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex16 - Reference to 0x6000.16 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex17 - Reference to 0x6000.17 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex18 - Reference to 0x6000.18 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex19 - Reference to 0x6000.19 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }}; /* Subindex20 - Reference to 0x6000.20 */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x1A00[] = "TxPDO process data mapping\000"
"SubIndex 001\000"
"SubIndex 002\000"
"SubIndex 003\000"
"SubIndex 004\000"
"SubIndex 005\000"
"SubIndex 006\000"
"SubIndex 007\000"
"SubIndex 008\000"
"SubIndex 009\000"
"SubIndex 010\000"
"SubIndex 011\000"
"SubIndex 012\000"
"SubIndex 013\000"
"SubIndex 014\000"
"SubIndex 015\000"
"SubIndex 016\000"
"SubIndex 017\000"
"SubIndex 018\000"
"SubIndex 019\000"
"SubIndex 020\000\377";
#endif //#ifdef _OBJD_

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 SI1; /* Subindex1 - Reference to 0x6000.1 */
UINT32 SI2; /* Subindex2 - Reference to 0x6000.2 */
UINT32 SI3; /* Subindex3 - Reference to 0x6000.3 */
UINT32 SI4; /* Subindex4 - Reference to 0x6000.4 */
UINT32 SI5; /* Subindex5 - Reference to 0x6000.5 */
UINT32 SI6; /* Subindex6 - Reference to 0x6000.6 */
UINT32 SI7; /* Subindex7 - Reference to 0x6000.7 */
UINT32 SI8; /* Subindex8 - Reference to 0x6000.8 */
UINT32 SI9; /* Subindex9 - Reference to 0x6000.9 */
UINT32 SI10; /* Subindex10 - Reference to 0x6000.10 */
UINT32 SI11; /* Subindex11 - Reference to 0x6000.11 */
UINT32 SI12; /* Subindex12 - Reference to 0x6000.12 */
UINT32 SI13; /* Subindex13 - Reference to 0x6000.13 */
UINT32 SI14; /* Subindex14 - Reference to 0x6000.14 */
UINT32 SI15; /* Subindex15 - Reference to 0x6000.15 */
UINT32 SI16; /* Subindex16 - Reference to 0x6000.16 */
UINT32 SI17; /* Subindex17 - Reference to 0x6000.17 */
UINT32 SI18; /* Subindex18 - Reference to 0x6000.18 */
UINT32 SI19; /* Subindex19 - Reference to 0x6000.19 */
UINT32 SI20; /* Subindex20 - Reference to 0x6000.20 */
} OBJ_STRUCT_PACKED_END
TOBJ1A00;
#endif //#ifndef _ENDTOOL3AXIS_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1A00 TxPDOProcessDataMapping0x1A00
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={20,0x60000110,0x60000210,0x60000320,0x60000420,0x60000520,0x60000620,0x60000710,0x60000820,0x60000920,0x60000A20,0x60000B20,0x60000C10,0x60000D20,0x60000E20,0x60000F20,0x60001020,0x60001120,0x60001220,0x60001310,0x60001420}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x1C12 : SyncManager 2 assignment
******************************************************************************/
/**
* \addtogroup 0x1C12 0x1C12 | SyncManager 2 assignment
* @{
* \brief Object 0x1C12 (SyncManager 2 assignment) definition
*/
#ifdef _OBJD_
/**
* \brief Entry descriptions<br>
* 
* Subindex 0<br>
* Subindex 1 - n (the same entry description is used)<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1C12[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }};

/**
* \brief Object name definition<br>
* For Subindex 1 to n the syntax 'Subindex XXX' is used
*/
OBJCONST UCHAR OBJMEM aName0x1C12[] = "SyncManager 2 assignment\000\377";
#endif //#ifdef _OBJD_

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16   u16SubIndex0;  /**< \brief Subindex 0 */
UINT16 aEntries[1];  /**< \brief Subindex 1 - 1 */
} OBJ_STRUCT_PACKED_END
TOBJ1C12;
#endif //#ifndef _ENDTOOL3AXIS_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1C12 sRxPDOassign
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={1,{0x1600}}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x1C13 : SyncManager 3 assignment
******************************************************************************/
/**
* \addtogroup 0x1C13 0x1C13 | SyncManager 3 assignment
* @{
* \brief Object 0x1C13 (SyncManager 3 assignment) definition
*/
#ifdef _OBJD_
/**
* \brief Entry descriptions<br>
* 
* Subindex 0<br>
* Subindex 1 - n (the same entry description is used)<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x1C13[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }};

/**
* \brief Object name definition<br>
* For Subindex 1 to n the syntax 'Subindex XXX' is used
*/
OBJCONST UCHAR OBJMEM aName0x1C13[] = "SyncManager 3 assignment\000\377";
#endif //#ifdef _OBJD_

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16   u16SubIndex0;  /**< \brief Subindex 0 */
UINT16 aEntries[1];  /**< \brief Subindex 1 - 1 */
} OBJ_STRUCT_PACKED_END
TOBJ1C13;
#endif //#ifndef _ENDTOOL3AXIS_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1C13 sTxPDOassign
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={1,{0x1A00}}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x6000 : TxPDO
******************************************************************************/
/**
* \addtogroup 0x6000 0x6000 | TxPDO
* @{
* \brief Object 0x6000 (TxPDO) definition
*/
#ifdef _OBJD_
/**
* \brief Object entry descriptions<br>
* <br>
* SubIndex 0<br>
* SubIndex 1 - Status<br>
* SubIndex 2 - Axis1_status<br>
* SubIndex 3 - Axis1_actual_pos<br>
* SubIndex 4 - Axis1_actual_vel<br>
* SubIndex 5 - Axis1_actual_torque<br>
* SubIndex 6 - Axis1_temp<br>
* SubIndex 7 - Axis2_status<br>
* SubIndex 8 - Axis2_actual_pos<br>
* SubIndex 9 - Axis2_actual_vel<br>
* SubIndex 10 - Axis2_actual_torque<br>
* SubIndex 11 - Axis2_temp<br>
* SubIndex 12 - Axis3_status<br>
* SubIndex 13 - Axis3_actual_pos<br>
* SubIndex 14 - Axis3_actual_vel<br>
* SubIndex 15 - Axis3_actual_torque<br>
* SubIndex 16 - Axis3_temp<br>
* SubIndex 17 - Sensor_VAL1<br>
* SubIndex 18 - Sensor_VAL2<br>
* SubIndex 19 - DI<br>
* SubIndex 20 - G_output<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6000[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }, /* Subindex1 - Status */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }, /* Subindex2 - Axis1_status */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex3 - Axis1_actual_pos */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex4 - Axis1_actual_vel */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex5 - Axis1_actual_torque */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex6 - Axis1_temp */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }, /* Subindex7 - Axis2_status */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex8 - Axis2_actual_pos */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex9 - Axis2_actual_vel */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex10 - Axis2_actual_torque */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex11 - Axis2_temp */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }, /* Subindex12 - Axis3_status */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex13 - Axis3_actual_pos */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex14 - Axis3_actual_vel */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex15 - Axis3_actual_torque */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex16 - Axis3_temp */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex17 - Sensor_VAL1 */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READ }, /* Subindex18 - Sensor_VAL2 */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }, /* Subindex19 - DI */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }}; /* Subindex20 - G_output */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x6000[] = "TxPDO\000"
"Status\000"
"Axis1_status\000"
"Axis1_actual_pos\000"
"Axis1_actual_vel\000"
"Axis1_actual_torque\000"
"Axis1_temp\000"
"Axis2_status\000"
"Axis2_actual_pos\000"
"Axis2_actual_vel\000"
"Axis2_actual_torque\000"
"Axis2_temp\000"
"Axis3_status\000"
"Axis3_actual_pos\000"
"Axis3_actual_vel\000"
"Axis3_actual_torque\000"
"Axis3_temp\000"
"Sensor_VAL1\000"
"Sensor_VAL2\000"
"DI\000"
"G_output\000\377";
#endif //#ifdef _OBJD_

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT16 Status; /* Subindex1 - Status */
UINT16 Axis1_status; /* Subindex2 - Axis1_status */
REAL32 Axis1_actual_pos; /* Subindex3 - Axis1_actual_pos */
REAL32 Axis1_actual_vel; /* Subindex4 - Axis1_actual_vel */
REAL32 Axis1_actual_torque; /* Subindex5 - Axis1_actual_torque */
REAL32 Axis1_temp; /* Subindex6 - Axis1_temp */
UINT16 Axis2_status; /* Subindex7 - Axis2_status */
REAL32 Axis2_actual_pos; /* Subindex8 - Axis2_actual_pos */
REAL32 Axis2_actual_vel; /* Subindex9 - Axis2_actual_vel */
REAL32 Axis2_actual_torque; /* Subindex10 - Axis2_actual_torque */
REAL32 Axis2_temp; /* Subindex11 - Axis2_temp */
UINT16 Axis3_status; /* Subindex12 - Axis3_status */
REAL32 Axis3_actual_pos; /* Subindex13 - Axis3_actual_pos */
REAL32 Axis3_actual_vel; /* Subindex14 - Axis3_actual_vel */
REAL32 Axis3_actual_torque; /* Subindex15 - Axis3_actual_torque */
REAL32 Axis3_temp; /* Subindex16 - Axis3_temp */
REAL32 Sensor_VAL1; /* Subindex17 - Sensor_VAL1 */
REAL32 Sensor_VAL2; /* Subindex18 - Sensor_VAL2 */
UINT16 DI; /* Subindex19 - DI */
UINT32 G_output; /* Subindex20 - G_output */
} OBJ_STRUCT_PACKED_END
TOBJ6000;
#endif //#ifndef _ENDTOOL3AXIS_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ6000 TxPDO0x6000
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={20,0x0000,0x0000,0x00000000,0x00000000,0x00000000,0x00000000,0x0000,0x00000000,0x00000000,0x00000000,0x00000000,0x0000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x0000,0x00000000}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x7000 : RxPDO
******************************************************************************/
/**
* \addtogroup 0x7000 0x7000 | RxPDO
* @{
* \brief Object 0x7000 (RxPDO) definition
*/
#ifdef _OBJD_
/**
* \brief Object entry descriptions<br>
* <br>
* SubIndex 0<br>
* SubIndex 1 - Axis1_ctrl_mode<br>
* SubIndex 2 - Axis1_target_pos<br>
* SubIndex 3 - Axis1_target_vel<br>
* SubIndex 4 - Axis1_torque<br>
* SubIndex 5 - Axis1_Kp<br>
* SubIndex 6 - Axis1_Kd<br>
* SubIndex 7 - Axis2_ctrl_mode<br>
* SubIndex 8 - Axis2_target_pos<br>
* SubIndex 9 - Axis2_target_vel<br>
* SubIndex 10 - Axis2_torque<br>
* SubIndex 11 - Axis2_Kp<br>
* SubIndex 12 - Axis2_Kd<br>
* SubIndex 13 - Axis3_ctrl_mode<br>
* SubIndex 14 - Axis3_target_pos<br>
* SubIndex 15 - Axis3_target_vel<br>
* SubIndex 16 - Axis3_torque<br>
* SubIndex 17 - Axis3_Kp<br>
* SubIndex 18 - Axis3_Kd<br>
* SubIndex 19 - DO<br>
* SubIndex 20 - G_Input<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x7000[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE }, /* Subindex1 - Axis1_ctrl_mode */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex2 - Axis1_target_pos */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex3 - Axis1_target_vel */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex4 - Axis1_torque */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex5 - Axis1_Kp */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex6 - Axis1_Kd */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE }, /* Subindex7 - Axis2_ctrl_mode */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex8 - Axis2_target_pos */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex9 - Axis2_target_vel */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex10 - Axis2_torque */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex11 - Axis2_Kp */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex12 - Axis2_Kd */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE }, /* Subindex13 - Axis3_ctrl_mode */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex14 - Axis3_target_pos */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex15 - Axis3_target_vel */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex16 - Axis3_torque */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex17 - Axis3_Kp */
{ DEFTYPE_REAL32 , 0x20 , ACCESS_READWRITE }, /* Subindex18 - Axis3_Kd */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE }, /* Subindex19 - DO */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE }}; /* Subindex20 - G_Input */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x7000[] = "RxPDO\000"
"Axis1_ctrl_mode\000"
"Axis1_target_pos\000"
"Axis1_target_vel\000"
"Axis1_torque\000"
"Axis1_Kp\000"
"Axis1_Kd\000"
"Axis2_ctrl_mode\000"
"Axis2_target_pos\000"
"Axis2_target_vel\000"
"Axis2_torque\000"
"Axis2_Kp\000"
"Axis2_Kd\000"
"Axis3_ctrl_mode\000"
"Axis3_target_pos\000"
"Axis3_target_vel\000"
"Axis3_torque\000"
"Axis3_Kp\000"
"Axis3_Kd\000"
"DO\000"
"G_Input\000\377";
#endif //#ifdef _OBJD_

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT16 Axis1_ctrl_mode; /* Subindex1 - Axis1_ctrl_mode */
REAL32 Axis1_target_pos; /* Subindex2 - Axis1_target_pos */
REAL32 Axis1_target_vel; /* Subindex3 - Axis1_target_vel */
REAL32 Axis1_torque; /* Subindex4 - Axis1_torque */
REAL32 Axis1_Kp; /* Subindex5 - Axis1_Kp */
REAL32 Axis1_Kd; /* Subindex6 - Axis1_Kd */
UINT16 Axis2_ctrl_mode; /* Subindex7 - Axis2_ctrl_mode */
REAL32 Axis2_target_pos; /* Subindex8 - Axis2_target_pos */
REAL32 Axis2_target_vel; /* Subindex9 - Axis2_target_vel */
REAL32 Axis2_torque; /* Subindex10 - Axis2_torque */
REAL32 Axis2_Kp; /* Subindex11 - Axis2_Kp */
REAL32 Axis2_Kd; /* Subindex12 - Axis2_Kd */
UINT16 Axis3_ctrl_mode; /* Subindex13 - Axis3_ctrl_mode */
REAL32 Axis3_target_pos; /* Subindex14 - Axis3_target_pos */
REAL32 Axis3_target_vel; /* Subindex15 - Axis3_target_vel */
REAL32 Axis3_torque; /* Subindex16 - Axis3_torque */
REAL32 Axis3_Kp; /* Subindex17 - Axis3_Kp */
REAL32 Axis3_Kd; /* Subindex18 - Axis3_Kd */
UINT16 DO; /* Subindex19 - DO */
UINT32 G_Input; /* Subindex20 - G_Input */
} OBJ_STRUCT_PACKED_END
TOBJ7000;
#endif //#ifndef _ENDTOOL3AXIS_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ7000 RxPDO0x7000
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={20,0x0000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x0000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x0000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x0000,0x00000000}
#endif
;
/** @}*/







#ifdef _OBJD_
TOBJECT    OBJMEM ApplicationObjDic[] = {
/* Object 0x1600 */
{NULL , NULL ,  0x1600 , {DEFTYPE_PDOMAPPING , 20 | (OBJCODE_REC << 8)} , asEntryDesc0x1600 , aName0x1600 , &RxPDOProcessDataMapping0x1600 , NULL , NULL , 0x0000 },
/* Object 0x1A00 */
{NULL , NULL ,  0x1A00 , {DEFTYPE_PDOMAPPING , 20 | (OBJCODE_REC << 8)} , asEntryDesc0x1A00 , aName0x1A00 , &TxPDOProcessDataMapping0x1A00 , NULL , NULL , 0x0000 },
/* Object 0x1C12 */
{NULL , NULL ,  0x1C12 , {DEFTYPE_UNSIGNED16 , 1 | (OBJCODE_ARR << 8)} , asEntryDesc0x1C12 , aName0x1C12 , &sRxPDOassign , NULL , NULL , 0x0000 },
/* Object 0x1C13 */
{NULL , NULL ,  0x1C13 , {DEFTYPE_UNSIGNED16 , 1 | (OBJCODE_ARR << 8)} , asEntryDesc0x1C13 , aName0x1C13 , &sTxPDOassign , NULL , NULL , 0x0000 },
/* Object 0x6000 */
{NULL , NULL ,  0x6000 , {DEFTYPE_RECORD , 20 | (OBJCODE_REC << 8)} , asEntryDesc0x6000 , aName0x6000 , &TxPDO0x6000 , NULL , NULL , 0x0000 },
/* Object 0x7000 */
{NULL , NULL ,  0x7000 , {DEFTYPE_RECORD , 20 | (OBJCODE_REC << 8)} , asEntryDesc0x7000 , aName0x7000 , &RxPDO0x7000 , NULL , NULL , 0x0000 },
{NULL,NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL}};
#endif    //#ifdef _OBJD_
#undef PROTO

/** @}*/
#define _ENDTOOL3AXIS_OBJECTS_H_
