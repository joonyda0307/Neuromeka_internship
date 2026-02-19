/**
* \addtogroup Endtool-3axis Endtool-3axis
* @{
*/

/**
\file Endtool-3axisObjects
\brief Endtool-3axis specific objects - CiA 402 based PDO mapping for 3-axis motor control

\note PDO Structure:
  - RxPDO: Motor control commands (PC -> Board)
  - TxPDO: Motor status feedback (Board -> PC)
  - Motor offsets: Motor1=0x60XX, Motor2=0x64XX, Motor3=0x68XX
*/

#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
#define PROTO
#else
#define PROTO extern
#endif

/*******************************************************************************
*                    RxPDO Objects (PC -> Board)
*******************************************************************************/

/******************************************************************************
*                    Object 0x6040 : ControlWord (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6040[] = {
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6040[] = "ControlWord1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { UINT16 ControlWord; } OBJ_STRUCT_PACKED_END TOBJ6040;
#endif
PROTO TOBJ6040 ControlWord0x6040
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6440 : ControlWord (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6440[] = {
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6440[] = "ControlWord2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { UINT16 ControlWord; } OBJ_STRUCT_PACKED_END TOBJ6440;
#endif
PROTO TOBJ6440 ControlWord0x6440
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6840 : ControlWord (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6840[] = {
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6840[] = "ControlWord3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { UINT16 ControlWord; } OBJ_STRUCT_PACKED_END TOBJ6840;
#endif
PROTO TOBJ6840 ControlWord0x6840
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x607A : TargetPosition (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x607A[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x607A[] = "TargetPosition1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 TargetPosition; } OBJ_STRUCT_PACKED_END TOBJ607A;
#endif
PROTO TOBJ607A TargetPosition0x607A
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x647A : TargetPosition (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x647A[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x647A[] = "TargetPosition2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 TargetPosition; } OBJ_STRUCT_PACKED_END TOBJ647A;
#endif
PROTO TOBJ647A TargetPosition0x647A
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x687A : TargetPosition (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x687A[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x687A[] = "TargetPosition3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 TargetPosition; } OBJ_STRUCT_PACKED_END TOBJ687A;
#endif
PROTO TOBJ687A TargetPosition0x687A
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x60FF : TargetVelocity (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x60FF[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x60FF[] = "TargetVelocity1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 TargetVelocity; } OBJ_STRUCT_PACKED_END TOBJ60FF;
#endif
PROTO TOBJ60FF TargetVelocity0x60FF
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x64FF : TargetVelocity (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x64FF[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x64FF[] = "TargetVelocity2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 TargetVelocity; } OBJ_STRUCT_PACKED_END TOBJ64FF;
#endif
PROTO TOBJ64FF TargetVelocity0x64FF
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x68FF : TargetVelocity (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x68FF[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x68FF[] = "TargetVelocity3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 TargetVelocity; } OBJ_STRUCT_PACKED_END TOBJ68FF;
#endif
PROTO TOBJ68FF TargetVelocity0x68FF
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6071 : TargetTorque (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6071[] = {
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6071[] = "TargetTorque1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT16 TargetTorque; } OBJ_STRUCT_PACKED_END TOBJ6071;
#endif
PROTO TOBJ6071 TargetTorque0x6071
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6471 : TargetTorque (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6471[] = {
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6471[] = "TargetTorque2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT16 TargetTorque; } OBJ_STRUCT_PACKED_END TOBJ6471;
#endif
PROTO TOBJ6471 TargetTorque0x6471
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6871 : TargetTorque (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6871[] = {
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6871[] = "TargetTorque3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT16 TargetTorque; } OBJ_STRUCT_PACKED_END TOBJ6871;
#endif
PROTO TOBJ6871 TargetTorque0x6871
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6060 : ModesOfOperation (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6060[] = {
{ DEFTYPE_INTEGER8 , 0x08 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6060[] = "ModesOfOperation1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT8 ModesOfOperation; } OBJ_STRUCT_PACKED_END TOBJ6060;
#endif
PROTO TOBJ6060 ModesOfOperation0x6060
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6460 : ModesOfOperation (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6460[] = {
{ DEFTYPE_INTEGER8 , 0x08 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6460[] = "ModesOfOperation2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT8 ModesOfOperation; } OBJ_STRUCT_PACKED_END TOBJ6460;
#endif
PROTO TOBJ6460 ModesOfOperation0x6460
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6860 : ModesOfOperation (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6860[] = {
{ DEFTYPE_INTEGER8 , 0x08 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6860[] = "ModesOfOperation3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT8 ModesOfOperation; } OBJ_STRUCT_PACKED_END TOBJ6860;
#endif
PROTO TOBJ6860 ModesOfOperation0x6860
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x60FE : PhysicalOutputs / Kp,Kd (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x60FE[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x60FE[] = "PhysicalOutputs1\000Kp1\000Kd1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 Kp;
UINT32 Kd;
} OBJ_STRUCT_PACKED_END TOBJ60FE;
#endif
PROTO TOBJ60FE PhysicalOutputs0x60FE
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={2,0,0}
#endif
;

/******************************************************************************
*                    Object 0x64FE : PhysicalOutputs / Kp,Kd (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x64FE[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x64FE[] = "PhysicalOutputs2\000Kp2\000Kd2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 Kp;
UINT32 Kd;
} OBJ_STRUCT_PACKED_END TOBJ64FE;
#endif
PROTO TOBJ64FE PhysicalOutputs0x64FE
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={2,0,0}
#endif
;

/******************************************************************************
*                    Object 0x68FE : PhysicalOutputs / Kp,Kd (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x68FE[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x68FE[] = "PhysicalOutputs3\000Kp3\000Kd3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 Kp;
UINT32 Kd;
} OBJ_STRUCT_PACKED_END TOBJ68FE;
#endif
PROTO TOBJ68FE PhysicalOutputs0x68FE
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={2,0,0}
#endif
;

/*******************************************************************************
*                    TxPDO Objects (Board -> PC)
*******************************************************************************/

/******************************************************************************
*                    Object 0x6041 : StatusWord (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6041[] = {
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6041[] = "StatusWord1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { UINT16 StatusWord; } OBJ_STRUCT_PACKED_END TOBJ6041;
#endif
PROTO TOBJ6041 StatusWord0x6041
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6441 : StatusWord (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6441[] = {
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6441[] = "StatusWord2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { UINT16 StatusWord; } OBJ_STRUCT_PACKED_END TOBJ6441;
#endif
PROTO TOBJ6441 StatusWord0x6441
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6841 : StatusWord (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6841[] = {
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6841[] = "StatusWord3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { UINT16 StatusWord; } OBJ_STRUCT_PACKED_END TOBJ6841;
#endif
PROTO TOBJ6841 StatusWord0x6841
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6064 : PositionActualValue (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6064[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6064[] = "PositionActualValue1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 PositionActualValue; } OBJ_STRUCT_PACKED_END TOBJ6064;
#endif
PROTO TOBJ6064 PositionActualValue0x6064
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6464 : PositionActualValue (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6464[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6464[] = "PositionActualValue2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 PositionActualValue; } OBJ_STRUCT_PACKED_END TOBJ6464;
#endif
PROTO TOBJ6464 PositionActualValue0x6464
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6864 : PositionActualValue (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6864[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6864[] = "PositionActualValue3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 PositionActualValue; } OBJ_STRUCT_PACKED_END TOBJ6864;
#endif
PROTO TOBJ6864 PositionActualValue0x6864
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x606C : VelocityActualValue (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x606C[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x606C[] = "VelocityActualValue1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 VelocityActualValue; } OBJ_STRUCT_PACKED_END TOBJ606C;
#endif
PROTO TOBJ606C VelocityActualValue0x606C
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x646C : VelocityActualValue (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x646C[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x646C[] = "VelocityActualValue2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 VelocityActualValue; } OBJ_STRUCT_PACKED_END TOBJ646C;
#endif
PROTO TOBJ646C VelocityActualValue0x646C
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x686C : VelocityActualValue (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x686C[] = {
{ DEFTYPE_INTEGER32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x686C[] = "VelocityActualValue3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT32 VelocityActualValue; } OBJ_STRUCT_PACKED_END TOBJ686C;
#endif
PROTO TOBJ686C VelocityActualValue0x686C
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6077 : TorqueActualValue (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6077[] = {
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6077[] = "TorqueActualValue1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT16 TorqueActualValue; } OBJ_STRUCT_PACKED_END TOBJ6077;
#endif
PROTO TOBJ6077 TorqueActualValue0x6077
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6477 : TorqueActualValue (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6477[] = {
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6477[] = "TorqueActualValue2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT16 TorqueActualValue; } OBJ_STRUCT_PACKED_END TOBJ6477;
#endif
PROTO TOBJ6477 TorqueActualValue0x6477
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6877 : TorqueActualValue (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6877[] = {
{ DEFTYPE_INTEGER16 , 0x10 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6877[] = "TorqueActualValue3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT16 TorqueActualValue; } OBJ_STRUCT_PACKED_END TOBJ6877;
#endif
PROTO TOBJ6877 TorqueActualValue0x6877
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6061 : ModesOfOperationDisplay (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6061[] = {
{ DEFTYPE_INTEGER8 , 0x08 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6061[] = "ModesOfOperationDisplay1\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT8 ModesOfOperationDisplay; } OBJ_STRUCT_PACKED_END TOBJ6061;
#endif
PROTO TOBJ6061 ModesOfOperationDisplay0x6061
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6461 : ModesOfOperationDisplay (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6461[] = {
{ DEFTYPE_INTEGER8 , 0x08 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6461[] = "ModesOfOperationDisplay2\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT8 ModesOfOperationDisplay; } OBJ_STRUCT_PACKED_END TOBJ6461;
#endif
PROTO TOBJ6461 ModesOfOperationDisplay0x6461
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x6861 : ModesOfOperationDisplay (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x6861[] = {
{ DEFTYPE_INTEGER8 , 0x08 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x6861[] = "ModesOfOperationDisplay3\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START { INT8 ModesOfOperationDisplay; } OBJ_STRUCT_PACKED_END TOBJ6861;
#endif
PROTO TOBJ6861 ModesOfOperationDisplay0x6861
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={0}
#endif
;

/******************************************************************************
*                    Object 0x60FD : DigitalInputs / Kp,Kd Echo (Motor 1)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x60FD[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x60FD[] = "DigitalInputs1\000Kp1_echo\000Kd1_echo\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 Kp_echo;
UINT32 Kd_echo;
} OBJ_STRUCT_PACKED_END TOBJ60FD;
#endif
PROTO TOBJ60FD DigitalInputs0x60FD
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={2,0,0}
#endif
;

/******************************************************************************
*                    Object 0x64FD : DigitalInputs / Kp,Kd Echo (Motor 2)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x64FD[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x64FD[] = "DigitalInputs2\000Kp2_echo\000Kd2_echo\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 Kp_echo;
UINT32 Kd_echo;
} OBJ_STRUCT_PACKED_END TOBJ64FD;
#endif
PROTO TOBJ64FD DigitalInputs0x64FD
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={2,0,0}
#endif
;

/******************************************************************************
*                    Object 0x68FD : DigitalInputs / Kp,Kd Echo (Motor 3)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x68FD[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x68FD[] = "DigitalInputs3\000Kp3_echo\000Kd3_echo\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 Kp_echo;
UINT32 Kd_echo;
} OBJ_STRUCT_PACKED_END TOBJ68FD;
#endif
PROTO TOBJ68FD DigitalInputs0x68FD
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={2,0,0}
#endif
;

/*******************************************************************************
*                    Digital I/O Objects (Button/LED Control)
*******************************************************************************/

/******************************************************************************
*                    Object 0x60A0 : Digital Input (Button)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x60A0[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ | OBJACCESS_TXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x60A0[] = "DigitalInput\000DI\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 DI;
} OBJ_STRUCT_PACKED_END TOBJ60A0;
#endif
PROTO TOBJ60A0 DigitalInput0x60A0
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={1, 0}
#endif
;

/******************************************************************************
*                    Object 0x60A1 : Digital Output (LED)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x60A1[] = {
{ DEFTYPE_UNSIGNED8 , 0x08 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READWRITE | OBJACCESS_RXPDOMAPPING }};
OBJCONST UCHAR OBJMEM aName0x60A1[] = "DigitalOutput\000DO\000\377";
#endif
#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 DO;
} OBJ_STRUCT_PACKED_END TOBJ60A1;
#endif
PROTO TOBJ60A1 DigitalOutput0x60A1
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={1, 0}
#endif
;

/*******************************************************************************
*                    PDO Mapping Objects
*******************************************************************************/

/******************************************************************************
*                    Object 0x1600 : RxPDO Mapping
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x1600[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }};  /* +1 for DO */

OBJCONST UCHAR OBJMEM aName0x1600[] = "RxPDO Mapping\000"
"ControlWord1\000"
"TargetPosition1\000"
"TargetVelocity1\000"
"TargetTorque1\000"
"ModesOfOperation1\000"
"Kp1\000"
"Kd1\000"
"ControlWord2\000"
"TargetPosition2\000"
"TargetVelocity2\000"
"TargetTorque2\000"
"ModesOfOperation2\000"
"Kp2\000"
"Kd2\000"
"ControlWord3\000"
"TargetPosition3\000"
"TargetVelocity3\000"
"TargetTorque3\000"
"ModesOfOperation3\000"
"Kp3\000"
"Kd3\000"
"DO\000\377";
#endif

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 aEntries[22];  /* 21 + 1 (DO) */
} OBJ_STRUCT_PACKED_END TOBJ1600;
#endif

PROTO TOBJ1600 RxPDOMapping0x1600
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={22, {
    0x60400010,  /* 0x6040:0, 16bit - ControlWord1 */
    0x607A0020,  /* 0x607A:0, 32bit - TargetPosition1 */
    0x60FF0020,  /* 0x60FF:0, 32bit - TargetVelocity1 */
    0x60710010,  /* 0x6071:0, 16bit - TargetTorque1 */
    0x60600008,  /* 0x6060:0, 8bit  - ModesOfOperation1 */
    0x60FE0120,  /* 0x60FE:1, 32bit - Kp1 */
    0x60FE0220,  /* 0x60FE:2, 32bit - Kd1 */
    0x64400010,  /* 0x6440:0, 16bit - ControlWord2 */
    0x647A0020,  /* 0x647A:0, 32bit - TargetPosition2 */
    0x64FF0020,  /* 0x64FF:0, 32bit - TargetVelocity2 */
    0x64710010,  /* 0x6471:0, 16bit - TargetTorque2 */
    0x64600008,  /* 0x6460:0, 8bit  - ModesOfOperation2 */
    0x64FE0120,  /* 0x64FE:1, 32bit - Kp2 */
    0x64FE0220,  /* 0x64FE:2, 32bit - Kd2 */
    0x68400010,  /* 0x6840:0, 16bit - ControlWord3 */
    0x687A0020,  /* 0x687A:0, 32bit - TargetPosition3 */
    0x68FF0020,  /* 0x68FF:0, 32bit - TargetVelocity3 */
    0x68710010,  /* 0x6871:0, 16bit - TargetTorque3 */
    0x68600008,  /* 0x6860:0, 8bit  - ModesOfOperation3 */
    0x68FE0120,  /* 0x68FE:1, 32bit - Kp3 */
    0x68FE0220,  /* 0x68FE:2, 32bit - Kd3 */
    0x60A10120   /* 0x60A1:1, 32bit - DO (Digital Output) */
}}
#endif
;

/******************************************************************************
*                    Object 0x1A00 : TxPDO Mapping
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x1A00[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ },
{ DEFTYPE_UNSIGNED32 , 0x20 , ACCESS_READ }};  /* +1 for DI */

OBJCONST UCHAR OBJMEM aName0x1A00[] = "TxPDO Mapping\000"
"StatusWord1\000"
"PositionActualValue1\000"
"VelocityActualValue1\000"
"TorqueActualValue1\000"
"ModesOfOperationDisplay1\000"
"Kp1_echo\000"
"Kd1_echo\000"
"StatusWord2\000"
"PositionActualValue2\000"
"VelocityActualValue2\000"
"TorqueActualValue2\000"
"ModesOfOperationDisplay2\000"
"Kp2_echo\000"
"Kd2_echo\000"
"StatusWord3\000"
"PositionActualValue3\000"
"VelocityActualValue3\000"
"TorqueActualValue3\000"
"ModesOfOperationDisplay3\000"
"Kp3_echo\000"
"Kd3_echo\000"
"DI\000\377";
#endif

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT32 aEntries[22];  /* 21 + 1 (DI) */
} OBJ_STRUCT_PACKED_END TOBJ1A00;
#endif

PROTO TOBJ1A00 TxPDOMapping0x1A00
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={22, {
    0x60410010,  /* 0x6041:0, 16bit - StatusWord1 */
    0x60640020,  /* 0x6064:0, 32bit - PositionActualValue1 */
    0x606C0020,  /* 0x606C:0, 32bit - VelocityActualValue1 */
    0x60770010,  /* 0x6077:0, 16bit - TorqueActualValue1 */
    0x60610008,  /* 0x6061:0, 8bit  - ModesOfOperationDisplay1 */
    0x60FD0120,  /* 0x60FD:1, 32bit - Kp1_echo */
    0x60FD0220,  /* 0x60FD:2, 32bit - Kd1_echo */
    0x64410010,  /* 0x6441:0, 16bit - StatusWord2 */
    0x64640020,  /* 0x6464:0, 32bit - PositionActualValue2 */
    0x646C0020,  /* 0x646C:0, 32bit - VelocityActualValue2 */
    0x64770010,  /* 0x6477:0, 16bit - TorqueActualValue2 */
    0x64610008,  /* 0x6461:0, 8bit  - ModesOfOperationDisplay2 */
    0x64FD0120,  /* 0x64FD:1, 32bit - Kp2_echo */
    0x64FD0220,  /* 0x64FD:2, 32bit - Kd2_echo */
    0x68410010,  /* 0x6841:0, 16bit - StatusWord3 */
    0x68640020,  /* 0x6864:0, 32bit - PositionActualValue3 */
    0x686C0020,  /* 0x686C:0, 32bit - VelocityActualValue3 */
    0x68770010,  /* 0x6877:0, 16bit - TorqueActualValue3 */
    0x68610008,  /* 0x6861:0, 8bit  - ModesOfOperationDisplay3 */
    0x68FD0120,  /* 0x68FD:1, 32bit - Kp3_echo */
    0x68FD0220,  /* 0x68FD:2, 32bit - Kd3_echo */
    0x60A00120   /* 0x60A0:1, 32bit - DI (Digital Input) */
}}
#endif
;

/******************************************************************************
*                    Object 0x1C12 : SyncManager 2 assignment (RxPDO)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x1C12[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }};
OBJCONST UCHAR OBJMEM aName0x1C12[] = "SyncManager 2 assignment\000\377";
#endif

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT16 aEntries[1];
} OBJ_STRUCT_PACKED_END TOBJ1C12;
#endif

PROTO TOBJ1C12 sRxPDOassign
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={1, {0x1600}}
#endif
;

/******************************************************************************
*                    Object 0x1C13 : SyncManager 3 assignment (TxPDO)
******************************************************************************/
#ifdef _OBJD_
OBJCONST TSDOINFOENTRYDESC OBJMEM asEntryDesc0x1C13[] = {
{ DEFTYPE_UNSIGNED8 , 0x8 , ACCESS_READ },
{ DEFTYPE_UNSIGNED16 , 0x10 , ACCESS_READ }};
OBJCONST UCHAR OBJMEM aName0x1C13[] = "SyncManager 3 assignment\000\377";
#endif

#ifndef _ENDTOOL3AXIS_OBJECTS_H_
typedef struct OBJ_STRUCT_PACKED_START {
UINT16 u16SubIndex0;
UINT16 aEntries[1];
} OBJ_STRUCT_PACKED_END TOBJ1C13;
#endif

PROTO TOBJ1C13 sTxPDOassign
#if defined(_ENDTOOL3AXIS_) && (_ENDTOOL3AXIS_ == 1)
={1, {0x1A00}}
#endif
;

/*******************************************************************************
*                    Application Object Dictionary
*******************************************************************************/
#ifdef _OBJD_
TOBJECT OBJMEM ApplicationObjDic[] = {
/* PDO Mapping Objects */
{NULL, NULL, 0x1600, {DEFTYPE_PDOMAPPING, 22 | (OBJCODE_REC << 8)}, asEntryDesc0x1600, aName0x1600, &RxPDOMapping0x1600, NULL, NULL, 0x0000},
{NULL, NULL, 0x1A00, {DEFTYPE_PDOMAPPING, 22 | (OBJCODE_REC << 8)}, asEntryDesc0x1A00, aName0x1A00, &TxPDOMapping0x1A00, NULL, NULL, 0x0000},
/* SyncManager Assignment */
{NULL, NULL, 0x1C12, {DEFTYPE_UNSIGNED16, 1 | (OBJCODE_ARR << 8)}, asEntryDesc0x1C12, aName0x1C12, &sRxPDOassign, NULL, NULL, 0x0000},
{NULL, NULL, 0x1C13, {DEFTYPE_UNSIGNED16, 1 | (OBJCODE_ARR << 8)}, asEntryDesc0x1C13, aName0x1C13, &sTxPDOassign, NULL, NULL, 0x0000},

/* RxPDO Objects - Motor 1 */
{NULL, NULL, 0x6040, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6040, aName0x6040, &ControlWord0x6040, NULL, NULL, 0x0000},
{NULL, NULL, 0x6060, {DEFTYPE_INTEGER8, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6060, aName0x6060, &ModesOfOperation0x6060, NULL, NULL, 0x0000},
{NULL, NULL, 0x6071, {DEFTYPE_INTEGER16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6071, aName0x6071, &TargetTorque0x6071, NULL, NULL, 0x0000},
{NULL, NULL, 0x607A, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x607A, aName0x607A, &TargetPosition0x607A, NULL, NULL, 0x0000},
{NULL, NULL, 0x60FE, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0x60FE, aName0x60FE, &PhysicalOutputs0x60FE, NULL, NULL, 0x0000},
{NULL, NULL, 0x60FF, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x60FF, aName0x60FF, &TargetVelocity0x60FF, NULL, NULL, 0x0000},

/* TxPDO Objects - Motor 1 */
{NULL, NULL, 0x6041, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6041, aName0x6041, &StatusWord0x6041, NULL, NULL, 0x0000},
{NULL, NULL, 0x6061, {DEFTYPE_INTEGER8, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6061, aName0x6061, &ModesOfOperationDisplay0x6061, NULL, NULL, 0x0000},
{NULL, NULL, 0x6064, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6064, aName0x6064, &PositionActualValue0x6064, NULL, NULL, 0x0000},
{NULL, NULL, 0x606C, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x606C, aName0x606C, &VelocityActualValue0x606C, NULL, NULL, 0x0000},
{NULL, NULL, 0x6077, {DEFTYPE_INTEGER16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6077, aName0x6077, &TorqueActualValue0x6077, NULL, NULL, 0x0000},
{NULL, NULL, 0x60FD, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0x60FD, aName0x60FD, &DigitalInputs0x60FD, NULL, NULL, 0x0000},

/* RxPDO Objects - Motor 2 */
{NULL, NULL, 0x6440, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6440, aName0x6440, &ControlWord0x6440, NULL, NULL, 0x0000},
{NULL, NULL, 0x6460, {DEFTYPE_INTEGER8, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6460, aName0x6460, &ModesOfOperation0x6460, NULL, NULL, 0x0000},
{NULL, NULL, 0x6471, {DEFTYPE_INTEGER16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6471, aName0x6471, &TargetTorque0x6471, NULL, NULL, 0x0000},
{NULL, NULL, 0x647A, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x647A, aName0x647A, &TargetPosition0x647A, NULL, NULL, 0x0000},
{NULL, NULL, 0x64FE, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0x64FE, aName0x64FE, &PhysicalOutputs0x64FE, NULL, NULL, 0x0000},
{NULL, NULL, 0x64FF, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x64FF, aName0x64FF, &TargetVelocity0x64FF, NULL, NULL, 0x0000},

/* TxPDO Objects - Motor 2 */
{NULL, NULL, 0x6441, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6441, aName0x6441, &StatusWord0x6441, NULL, NULL, 0x0000},
{NULL, NULL, 0x6461, {DEFTYPE_INTEGER8, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6461, aName0x6461, &ModesOfOperationDisplay0x6461, NULL, NULL, 0x0000},
{NULL, NULL, 0x6464, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6464, aName0x6464, &PositionActualValue0x6464, NULL, NULL, 0x0000},
{NULL, NULL, 0x646C, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x646C, aName0x646C, &VelocityActualValue0x646C, NULL, NULL, 0x0000},
{NULL, NULL, 0x6477, {DEFTYPE_INTEGER16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6477, aName0x6477, &TorqueActualValue0x6477, NULL, NULL, 0x0000},
{NULL, NULL, 0x64FD, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0x64FD, aName0x64FD, &DigitalInputs0x64FD, NULL, NULL, 0x0000},

/* RxPDO Objects - Motor 3 */
{NULL, NULL, 0x6840, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6840, aName0x6840, &ControlWord0x6840, NULL, NULL, 0x0000},
{NULL, NULL, 0x6860, {DEFTYPE_INTEGER8, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6860, aName0x6860, &ModesOfOperation0x6860, NULL, NULL, 0x0000},
{NULL, NULL, 0x6871, {DEFTYPE_INTEGER16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6871, aName0x6871, &TargetTorque0x6871, NULL, NULL, 0x0000},
{NULL, NULL, 0x687A, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x687A, aName0x687A, &TargetPosition0x687A, NULL, NULL, 0x0000},
{NULL, NULL, 0x68FE, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0x68FE, aName0x68FE, &PhysicalOutputs0x68FE, NULL, NULL, 0x0000},
{NULL, NULL, 0x68FF, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x68FF, aName0x68FF, &TargetVelocity0x68FF, NULL, NULL, 0x0000},

/* TxPDO Objects - Motor 3 */
{NULL, NULL, 0x6841, {DEFTYPE_UNSIGNED16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6841, aName0x6841, &StatusWord0x6841, NULL, NULL, 0x0000},
{NULL, NULL, 0x6861, {DEFTYPE_INTEGER8, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6861, aName0x6861, &ModesOfOperationDisplay0x6861, NULL, NULL, 0x0000},
{NULL, NULL, 0x6864, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6864, aName0x6864, &PositionActualValue0x6864, NULL, NULL, 0x0000},
{NULL, NULL, 0x686C, {DEFTYPE_INTEGER32, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x686C, aName0x686C, &VelocityActualValue0x686C, NULL, NULL, 0x0000},
{NULL, NULL, 0x6877, {DEFTYPE_INTEGER16, 0 | (OBJCODE_VAR << 8)}, asEntryDesc0x6877, aName0x6877, &TorqueActualValue0x6877, NULL, NULL, 0x0000},
{NULL, NULL, 0x68FD, {DEFTYPE_RECORD, 2 | (OBJCODE_REC << 8)}, asEntryDesc0x68FD, aName0x68FD, &DigitalInputs0x68FD, NULL, NULL, 0x0000},

/* Digital I/O Objects */
{NULL, NULL, 0x60A0, {DEFTYPE_RECORD, 1 | (OBJCODE_REC << 8)}, asEntryDesc0x60A0, aName0x60A0, &DigitalInput0x60A0, NULL, NULL, 0x0000},
{NULL, NULL, 0x60A1, {DEFTYPE_RECORD, 1 | (OBJCODE_REC << 8)}, asEntryDesc0x60A1, aName0x60A1, &DigitalOutput0x60A1, NULL, NULL, 0x0000},

/* End marker */
{NULL, NULL, 0xFFFF, {0, 0}, NULL, NULL, NULL, NULL, NULL, 0x0000}
};
#endif //#ifdef _OBJD_

#undef PROTO
/** @}*/
#define _ENDTOOL3AXIS_OBJECTS_H_
