
#ifndef _UWR_GRIPPER_H_
#define _UWR_GRIPPER_H_


//RS485 Grippers
#define RS485_GRIPPER_NONE		0
#define RS485_GRIPPER_ROBOTIQ	1
#define RS485_GRIPPER_DH_PGE	2
#define RS485_GRIPPER_SUSGRIP	3

//common definitions: indirect control
#define SLAVE_ID_COMMON			0xFF	//if slave_id = 0xFF, gripper is controlled by Firmware internally

#define FC_EXT_AUTO_DETECT		0x31	//re-initialize gripper auto detecting process
#define FC_EXT_SET_TYPE			0x32	//force set gripper type
#define FC_EXT_ACTIVATE			0x33	//activate gripper
#define FC_EXT_RESET			0x34	//reset gripper

#define FC_EXT_SET_POS			0x41	//set position
#define FC_EXT_SET_VEL			0x42	//set velocity
#define FC_EXT_SET_TOR			0x44	//set torque (closing torque)
#define FC_EXT_SET_O_TOR		0x45	//set opening torque (for DH gripper only)
#define FC_EXT_SET_PVT			0x47	//set all position, velocity and torque

#define FC_EXT_GET_POS			0x51	//read position
#define FC_EXT_GET_VEL			0x52	//read velocity (may not exist in some grippers)
#define FC_EXT_GET_TOR			0x54	//read torque
#define FC_EXT_GET_O_TOR		0x55	//read opening torque (DH gripper only)
//#define FC_EXT_GET_PVT			0x57	//read position, velocity and torque (not implemented)
#define FC_EXT_GET_STATE		0x58	//read gripper status and faults
#define FC_EXT_GET_INIT_STATE	0x59	//dh gripper only, get initilization state
#define FC_EXT_GET_DATA			0x5F	//read all data


#endif //
