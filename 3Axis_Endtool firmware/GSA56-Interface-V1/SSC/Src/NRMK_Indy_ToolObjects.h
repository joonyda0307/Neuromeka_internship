/**
* \addtogroup NRMK_Indy_Tool NRMK_Indy_Tool
* @{
*/

/**
\file NRMK_Indy_ToolObjects
\author ET9300Utilities.ApplicationHandler (Version 1.3.6.0) | EthercatSSC@beckhoff.com

\brief NRMK_Indy_Tool specific objects<br>
\brief NOTE : This file will be overwritten if a new object dictionary is generated!<br>
*/

#if defined(_NRMK__INDY__TOOL_) && (_NRMK__INDY__TOOL_ == 1)
#define PROTO
#else
#define PROTO extern
#endif
/******************************************************************************
*                    Object 0x1600 : HRI_OUT process data mapping
******************************************************************************/
/**
* \addtogroup 0x1600 0x1600 | HRI_OUT process data mapping
* @{
* \brief Object 0x1600 (HRI_OUT process data mapping) definition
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
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }}; /* Subindex12 - Reference to 0x7000.12 */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x1600[] = "HRI_OUT process data mapping\000"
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
"SubIndex 012\000\377";
#endif //#ifdef _OBJD_

#ifndef _NRMK__INDY__TOOL_OBJECTS_H_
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
} OBJ_STRUCT_PACKED_END
TOBJ1600;
#endif //#ifndef _NRMK__INDY__TOOL_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1600 HRI_OUTProcessDataMapping0x1600
#if defined(_NRMK__INDY__TOOL_) && (_NRMK__INDY__TOOL_ == 1)
={12,0x70000108,0x70000208,0x70000320,0x70000408,0x70000508,0x70000608,0x70000708,0x70000810,0x70000910,0x70000A20,0x70000B20,0x70000C10}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x1A00 : HRI_IN process data mapping
******************************************************************************/
/**
* \addtogroup 0x1A00 0x1A00 | HRI_IN process data mapping
* @{
* \brief Object 0x1A00 (HRI_IN process data mapping) definition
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
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }}; /* Subindex14 - Reference to 0x6000.14 */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x1A00[] = "HRI_IN process data mapping\000"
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
"SubIndex 014\000\377";
#endif //#ifdef _OBJD_

#ifndef _NRMK__INDY__TOOL_OBJECTS_H_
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
} OBJ_STRUCT_PACKED_END
TOBJ1A00;
#endif //#ifndef _NRMK__INDY__TOOL_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1A00 HRI_INProcessDataMapping0x1A00
#if defined(_NRMK__INDY__TOOL_) && (_NRMK__INDY__TOOL_ == 1)
={14,0x60000108,0x60000208,0x60000310,0x60000410,0x60000510,0x60000610,0x60000710,0x60000810,0x60000908,0x60000A08,0x60000B10,0x60000C10,0x60000D20,0x60000E20}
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

#ifndef _NRMK__INDY__TOOL_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16   u16SubIndex0;  /**< \brief Subindex 0 */
UINT16 aEntries[1];  /**< \brief Subindex 1 - 1 */
} OBJ_STRUCT_PACKED_END
TOBJ1C12;
#endif //#ifndef _NRMK__INDY__TOOL_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1C12 sRxPDOassign
#if defined(_NRMK__INDY__TOOL_) && (_NRMK__INDY__TOOL_ == 1)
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

#ifndef _NRMK__INDY__TOOL_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16   u16SubIndex0;  /**< \brief Subindex 0 */
UINT16 aEntries[1];  /**< \brief Subindex 1 - 1 */
} OBJ_STRUCT_PACKED_END
TOBJ1C13;
#endif //#ifndef _NRMK__INDY__TOOL_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ1C13 sTxPDOassign
#if defined(_NRMK__INDY__TOOL_) && (_NRMK__INDY__TOOL_ == 1)
={1,{0x1A00}}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x6000 : HRI_IN
******************************************************************************/
/**
* \addtogroup 0x6000 0x6000 | HRI_IN
* @{
* \brief Object 0x6000 (HRI_IN) definition
*/
#ifdef _OBJD_
/**
* \brief Object entry descriptions<br>
* <br>
* SubIndex 0<br>
* SubIndex 1 - iStatus<br>
* SubIndex 2 - iButton<br>
* SubIndex 3 - FT_Raw_Fx<br>
* SubIndex 4 - FT_Raw_Fy<br>
* SubIndex 5 - FT_Raw_Fz<br>
* SubIndex 6 - FT_Raw_Tx<br>
* SubIndex 7 - FT_Raw_Ty<br>
* SubIndex 8 - FT_Raw_Tz<br>
* SubIndex 9 - FT_OverloadStatus<br>
* SubIndex 10 - FT_ErrorFlag<br>
* SubIndex 11 - Analog_In1<br>
* SubIndex 12 - Analog_In2<br>
* SubIndex 13 - Rx485_Rx_Word1<br>
* SubIndex 14 - Rx485_Rx_Word2<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x6000[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ }, /* Subindex1 - iStatus */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ }, /* Subindex2 - iButton */
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ }, /* Subindex3 - FT_Raw_Fx */
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ }, /* Subindex4 - FT_Raw_Fy */
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ }, /* Subindex5 - FT_Raw_Fz */
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ }, /* Subindex6 - FT_Raw_Tx */
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ }, /* Subindex7 - FT_Raw_Ty */
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ }, /* Subindex8 - FT_Raw_Tz */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ }, /* Subindex9 - FT_OverloadStatus */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ }, /* Subindex10 - FT_ErrorFlag */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }, /* Subindex11 - Analog_In1 */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }, /* Subindex12 - Analog_In2 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }, /* Subindex13 - Rx485_Rx_Word1 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }}; /* Subindex14 - Rx485_Rx_Word2 */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x6000[] = "HRI_IN\000"
"iStatus\000"
"iButton\000"
"FT_Raw_Fx\000"
"FT_Raw_Fy\000"
"FT_Raw_Fz\000"
"FT_Raw_Tx\000"
"FT_Raw_Ty\000"
"FT_Raw_Tz\000"
"FT_OverloadStatus\000"
"FT_ErrorFlag\000"
"Analog_In1\000"
"Analog_In2\000"
"Rx485_Rx_Word1\000"
"Rx485_Rx_Word2\000\377";
#endif //#ifdef _OBJD_

#ifndef _NRMK__INDY__TOOL_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT8 IStatus; /* Subindex1 - iStatus */
UINT8 IButton; /* Subindex2 - iButton */
INT16 FT_Raw_Fx; /* Subindex3 - FT_Raw_Fx */
INT16 FT_Raw_Fy; /* Subindex4 - FT_Raw_Fy */
INT16 FT_Raw_Fz; /* Subindex5 - FT_Raw_Fz */
INT16 FT_Raw_Tx; /* Subindex6 - FT_Raw_Tx */
INT16 FT_Raw_Ty; /* Subindex7 - FT_Raw_Ty */
INT16 FT_Raw_Tz; /* Subindex8 - FT_Raw_Tz */
UINT8 FT_OverloadStatus; /* Subindex9 - FT_OverloadStatus */
UINT8 FT_ErrorFlag; /* Subindex10 - FT_ErrorFlag */
UINT16 Analog_In1; /* Subindex11 - Analog_In1 */
UINT16 Analog_In2; /* Subindex12 - Analog_In2 */
UINT32 Rx485_Rx_Word1; /* Subindex13 - Rx485_Rx_Word1 */
UINT32 Rx485_Rx_Word2; /* Subindex14 - Rx485_Rx_Word2 */
} OBJ_STRUCT_PACKED_END
TOBJ6000;
#endif //#ifndef _NRMK__INDY__TOOL_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ6000 HRI_IN0x6000
#if defined(_NRMK__INDY__TOOL_) && (_NRMK__INDY__TOOL_ == 1)
={14,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}
#endif
;
/** @}*/



/******************************************************************************
*                    Object 0x7000 : HRI_OUT
******************************************************************************/
/**
* \addtogroup 0x7000 0x7000 | HRI_OUT
* @{
* \brief Object 0x7000 (HRI_OUT) definition
*/
#ifdef _OBJD_
/**
* \brief Object entry descriptions<br>
* <br>
* SubIndex 0<br>
* SubIndex 1 - iLed<br>
* SubIndex 2 - iGripper<br>
* SubIndex 3 - FT_ConfigParam<br>
* SubIndex 4 - LED_Mode<br>
* SubIndex 5 - LED_G<br>
* SubIndex 6 - LED_R<br>
* SubIndex 7 - LED_B<br>
* SubIndex 8 - Analog_Out1<br>
* SubIndex 9 - Analog_Out2<br>
* SubIndex 10 - Rx485_Tx_Word1<br>
* SubIndex 11 - Rx485_Tx_Word2<br>
* SubIndex 12 - LED_Ring_Dim<br>
*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM asEntryDesc0x7000[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READWRITE }, /* Subindex1 - iLed */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READWRITE }, /* Subindex2 - iGripper */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE }, /* Subindex3 - FT_ConfigParam */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READWRITE }, /* Subindex4 - LED_Mode */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READWRITE }, /* Subindex5 - LED_G */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READWRITE }, /* Subindex6 - LED_R */
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READWRITE }, /* Subindex7 - LED_B */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE }, /* Subindex8 - Analog_Out1 */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE }, /* Subindex9 - Analog_Out2 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE }, /* Subindex10 - Rx485_Tx_Word1 */
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE }, /* Subindex11 - Rx485_Tx_Word2 */
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE }}; /* Subindex12 - LED_Ring_Dim */

/**
* \brief Object/Entry names
*/
OBJCONST UCHAR OBJMEM aName0x7000[] = "HRI_OUT\000"
"iLed\000"
"iGripper\000"
"FT_ConfigParam\000"
"LED_Mode\000"
"LED_G\000"
"LED_R\000"
"LED_B\000"
"Analog_Out1\000"
"Analog_Out2\000"
"Rx485_Tx_Word1\000"
"Rx485_Tx_Word2\000"
"LED_Ring_Dim\000\377";
#endif //#ifdef _OBJD_

#ifndef _NRMK__INDY__TOOL_OBJECTS_H_
/**
* \brief Object structure
*/
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT8 ILed; /* Subindex1 - iLed */
UINT8 IGripper; /* Subindex2 - iGripper */
UINT32 FT_ConfigParam; /* Subindex3 - FT_ConfigParam */
UINT8 LED_Mode; /* Subindex4 - LED_Mode */
UINT8 LED_G; /* Subindex5 - LED_G */
UINT8 LED_R; /* Subindex6 - LED_R */
UINT8 LED_B; /* Subindex7 - LED_B */
UINT16 Analog_Out1; /* Subindex8 - Analog_Out1 */
UINT16 Analog_Out2; /* Subindex9 - Analog_Out2 */
UINT32 Rx485_Tx_Word1; /* Subindex10 - Rx485_Tx_Word1 */
UINT32 Rx485_Tx_Word2; /* Subindex11 - Rx485_Tx_Word2 */
UINT16 LED_Ring_Dim; /* Subindex12 - LED_Ring_Dim */
} OBJ_STRUCT_PACKED_END
TOBJ7000;
#endif //#ifndef _NRMK__INDY__TOOL_OBJECTS_H_

/**
* \brief Object variable
*/
PROTO TOBJ7000 HRI_OUT0x7000
#if defined(_NRMK__INDY__TOOL_) && (_NRMK__INDY__TOOL_ == 1)
={12,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}
#endif
;
/** @}*/







#ifdef _OBJD_
TOBJECT    OBJMEM ApplicationObjDic[] = {
/* Object 0x1600 */
{NULL , NULL ,  0x1600 , {DEFTYPE_PDOMAPPING , 12 | (OBJCODE_REC << 8)} , asEntryDesc0x1600 , aName0x1600 , &HRI_OUTProcessDataMapping0x1600, NULL , NULL , 0x0000 },
/* Object 0x1A00 */
{NULL , NULL ,  0x1A00 , {DEFTYPE_PDOMAPPING , 14 | (OBJCODE_REC << 8)} , asEntryDesc0x1A00 , aName0x1A00 , &HRI_INProcessDataMapping0x1A00, NULL , NULL , 0x0000 },
/* Object 0x1C12 */
{NULL , NULL ,  0x1C12 , {DEFTYPE_UNSIGNED16 , 1 | (OBJCODE_ARR << 8)} , asEntryDesc0x1C12 , aName0x1C12 , &sRxPDOassign, NULL , NULL , 0x0000 },
/* Object 0x1C13 */
{NULL , NULL ,  0x1C13 , {DEFTYPE_UNSIGNED16 , 1 | (OBJCODE_ARR << 8)} , asEntryDesc0x1C13 , aName0x1C13 , &sTxPDOassign, NULL , NULL , 0x0000 },
/* Object 0x6000 */
{NULL , NULL ,  0x6000 , {DEFTYPE_RECORD , 14 | (OBJCODE_REC << 8)} , asEntryDesc0x6000 , aName0x6000 , &HRI_IN0x6000, NULL , NULL , 0x0000 },
/* Object 0x7000 */
{NULL , NULL ,  0x7000 , {DEFTYPE_RECORD , 12 | (OBJCODE_REC << 8)} , asEntryDesc0x7000 , aName0x7000 , &HRI_OUT0x7000, NULL , NULL , 0x0000 },
{NULL,NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL}};
#endif    //#ifdef _OBJD_
#undef PROTO

/** @}*/
#define _NRMK__INDY__TOOL_OBJECTS_H_
