from time import sleep
import numpy as np
from enum import IntEnum
from struct import unpack
from struct import pack


class Motor:
    def __init__(self, MotorType, SlaveID, MasterID):
        """
        Define motor object
        :param MotorType: Motor type
        :param SlaveID: Motor CAN ID
        :param MasterID: Master ID (recommended not to set 0)
        """
        self.Pd = float(0)  # Desired position
        self.Vd = float(0)  # Desired velocity
        self.state_q = float(0)  # Current position
        self.state_dq = float(0)  # Current velocity
        self.state_tau = float(0)  # Current torque
        self.SlaveID = SlaveID  # Motor CAN ID
        self.MasterID = MasterID  # Master ID
        self.MotorType = MotorType  # Motor type
        self.isEnable = False  # Enable status
        self.NowControlMode = Control_Type.MIT  # Current control mode
        self.temp_param_dict = {}  # Temporary parameter dictionary

    def recv_data(self, q: float, dq: float, tau: float):
        """
        Receive motor feedback data
        :param q: position
        :param dq: velocity
        :param tau: torque
        """
        self.state_q = q
        self.state_dq = dq
        self.state_tau = tau

    def getPosition(self):
        """
        Get motor position
        :return: motor position
        """
        return self.state_q

    def getVelocity(self):
        """
        Get motor velocity
        :return: motor velocity
        """
        return self.state_dq

    def getTorque(self):
        """
        Get motor torque
        :return: motor torque
        """
        return self.state_tau

    def getParam(self, RID):
        """
        Get internal motor parameter (must be read in advance)
        :param RID: Motor parameter ID
        :return: Motor parameter value
        """
        if RID in self.temp_param_dict:
            return self.temp_param_dict[RID]
        else:
            return None


class MotorControl:
    send_data_frame = np.array(
        [0x55, 0xAA, 0x1e, 0x03, 0x01, 0x00, 0x00, 0x00, 0x0a, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0, 0x00, 0x08, 0x00,
         0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0x00], np.uint8)
    #                4310           4310_48        4340           4340_48
    Limit_Param = [[12.5, 30, 10], [12.5, 50, 10], [12.5, 8, 28], [12.5, 10, 28],
                   # 6006           8006           8009            10010L         10010
                   [12.5, 45, 20], [12.5, 45, 40], [12.5, 45, 54], [12.5, 25, 200], [12.5, 20, 200]]

    def __init__(self, serial_device):
        """
        Define motor control object
        :param serial_device: serial object
        """
        self.serial_ = serial_device
        self.motors_map = dict()  # Motor map/dictionary
        self.data_save = bytes()  # Buffer for unprocessed bytes
        if self.serial_.is_open:  # Open serial port
            print("Serial port already open")
            serial_device.close()
        self.serial_.open()

    def controlMIT(self, DM_Motor, kp: float, kd: float, q: float, dq: float, tau: float):
        """
        DM motor MIT control mode function
        :param DM_Motor: Motor object
        :param kp: Position gain
        :param kd: Velocity gain
        :param q: Desired position
        :param dq: Desired velocity
        :param tau: Desired torque
        """
        if DM_Motor.SlaveID not in self.motors_map:
            print("controlMIT ERROR : Motor ID not found")
            return
        kp_uint = float_to_uint(kp, 0, 500, 12)
        kd_uint = float_to_uint(kd, 0, 5, 12)
        MotorType = DM_Motor.MotorType
        Q_MAX = self.Limit_Param[MotorType][0]
        DQ_MAX = self.Limit_Param[MotorType][1]
        TAU_MAX = self.Limit_Param[MotorType][2]
        q_uint = float_to_uint(q, -Q_MAX, Q_MAX, 16)
        dq_uint = float_to_uint(dq, -DQ_MAX, DQ_MAX, 12)
        tau_uint = float_to_uint(tau, -TAU_MAX, TAU_MAX, 12)
        data_buf = np.array([0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00], np.uint8)
        data_buf[0] = (q_uint >> 8) & 0xff
        data_buf[1] = q_uint & 0xff
        data_buf[2] = dq_uint >> 4
        data_buf[3] = ((dq_uint & 0xf) << 4) | ((kp_uint >> 8) & 0xf)
        data_buf[4] = kp_uint & 0xff
        data_buf[5] = kd_uint >> 4
        data_buf[6] = ((kd_uint & 0xf) << 4) | ((tau_uint >> 8) & 0xf)
        data_buf[7] = tau_uint & 0xff
        self.__send_data(DM_Motor.SlaveID, data_buf)
        self.recv()  # receive the data from serial port

    def control_delay(self, DM_Motor, kp: float, kd: float, q: float, dq: float, tau: float, delay: float):
        """
        DM motor MIT control mode (with delay)
        :param DM_Motor: Motor object
        :param kp: Position gain
        :param kd: Velocity gain
        :param q: Desired position
        :param dq: Desired velocity
        :param tau: Desired torque
        :param delay: Delay time (seconds)
        """
        self.controlMIT(DM_Motor, kp, kd, q, dq, tau)
        sleep(delay)

    def control_Pos_Vel(self, Motor, P_desired: float, V_desired: float):
        """
        Motor position-velocity control mode
        :param Motor: Motor object
        :param P_desired: Desired position
        :param V_desired: Desired velocity
        """
        if Motor.SlaveID not in self.motors_map:
            print("Control Pos_Vel Error : Motor ID not found")
            return
        motorid = 0x100 + Motor.SlaveID
        data_buf = np.array([0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00], np.uint8)
        P_desired_uint8s = float_to_uint8s(P_desired)
        V_desired_uint8s = float_to_uint8s(V_desired)
        data_buf[0:4] = P_desired_uint8s
        data_buf[4:8] = V_desired_uint8s
        self.__send_data(motorid, data_buf)
        # time.sleep(0.001)
        self.recv()  # receive the data from serial port

    def control_Vel(self, Motor, Vel_desired):
        """
        Motor velocity control mode
        :param Motor: Motor object
        :param Vel_desired: Desired velocity
        """
        if Motor.SlaveID not in self.motors_map:
            print("control_VEL ERROR : Motor ID not found")
            return
        motorid = 0x200 + Motor.SlaveID
        data_buf = np.array([0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00], np.uint8)
        Vel_desired_uint8s = float_to_uint8s(Vel_desired)
        data_buf[0:4] = Vel_desired_uint8s
        self.__send_data(motorid, data_buf)
        self.recv()  # receive the data from serial port

    def control_pos_force(self, Motor, Pos_des: float, Vel_des, i_des):
        """
        Motor position–force hybrid control mode
        :param Pos_des: Desired position (unit: rad)
        :param Vel_des: Desired velocity (unit: rad/s, scaled ×100)
        :param i_des: Desired current per-unit (scaled ×10000)
        Per-unit current: actual / max current (max current printed at power-on)
        """
        if Motor.SlaveID not in self.motors_map:
            print("control_pos_vel ERROR : Motor ID not found")
            return
        motorid = 0x300 + Motor.SlaveID
        data_buf = np.array([0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00], np.uint8)
        Pos_desired_uint8s = float_to_uint8s(Pos_des)
        data_buf[0:4] = Pos_desired_uint8s
        Vel_uint = np.uint16(Vel_des)
        ides_uint = np.uint16(i_des)
        data_buf[4] = Vel_uint & 0xff
        data_buf[5] = Vel_uint >> 8
        data_buf[6] = ides_uint & 0xff
        data_buf[7] = ides_uint >> 8
        self.__send_data(motorid, data_buf)
        self.recv()  # receive the data from serial port

    def enable(self, Motor):
        """
        Enable motor
        Prefer enabling a few seconds after power-on
        :param Motor: Motor object
        """
        self.__control_cmd(Motor, np.uint8(0xFC))
        sleep(0.1)
        self.recv()  # receive the data from serial port

    def enable_old(self, Motor, ControlMode):
        """
        Enable motor for old firmware (compatibility with legacy firmware)
        Old firmware annoyingly requires an additional offset when enabling
        Prefer enabling a few seconds after power-on
        :param Motor: Motor object
        """
        data_buf = np.array([0xff, 0xff, 0xff, 0xff, 0xff,
                            0xff, 0xff, 0xfc], np.uint8)
        enable_id = ((int(ControlMode)-1) << 2) + Motor.SlaveID
        self.__send_data(enable_id, data_buf)
        sleep(0.1)
        self.recv()  # receive the data from serial port

    def disable(self, Motor):
        """
        Disable motor
        :param Motor: Motor object
        """
        self.__control_cmd(Motor, np.uint8(0xFD))
        sleep(0.01)

    def set_zero_position(self, Motor):
        """
        Set motor zero position
        :param Motor: Motor object
        """
        self.__control_cmd(Motor, np.uint8(0xFE))
        sleep(0.1)
        self.recv()  # receive the data from serial port

    def recv(self):
        # Also include leftover unparsed bytes from previous read

        data_recv = b''.join([self.data_save, self.serial_.read_all()])
        packets = self.__extract_packets(data_recv)
        for packet in packets:
            data = packet[7:15]
            CANID = (packet[6] << 24) | (packet[5] << 16) | (
                packet[4] << 8) | packet[3]
            CMD = packet[1]
            self.__process_packet(data, CANID, CMD)

    def recv_set_param_data(self):
        data_recv = self.serial_.read_all()
        packets = self.__extract_packets(data_recv)
        for packet in packets:
            data = packet[7:15]
            CANID = (packet[6] << 24) | (packet[5] << 16) | (
                packet[4] << 8) | packet[3]
            CMD = packet[1]
            self.__process_set_param_packet(data, CANID, CMD)

    def __process_packet(self, data, CANID, CMD):
        if CMD == 0x11:
            if CANID in self.motors_map:
                q_uint = np.uint16((np.uint16(data[1]) << 8) | data[2])
                dq_uint = np.uint16((np.uint16(data[3]) << 4) | (data[4] >> 4))
                tau_uint = np.uint16(((data[4] & 0xf) << 8) | data[5])
                MotorType_recv = self.motors_map[CANID].MotorType
                Q_MAX = self.Limit_Param[MotorType_recv][0]
                DQ_MAX = self.Limit_Param[MotorType_recv][1]
                TAU_MAX = self.Limit_Param[MotorType_recv][2]
                recv_q = uint_to_float(q_uint, -Q_MAX, Q_MAX, 16)
                recv_dq = uint_to_float(dq_uint, -DQ_MAX, DQ_MAX, 12)
                recv_tau = uint_to_float(tau_uint, -TAU_MAX, TAU_MAX, 12)
                self.motors_map[CANID].recv_data(recv_q, recv_dq, recv_tau)

    def __process_set_param_packet(self, data, CANID, CMD):
        if CMD == 0x11 and (data[2] == 0x33 or data[2] == 0x55):
            masterid = CANID
            slaveId = ((data[1] << 8) | data[0])
            if CANID == 0x00:  # Prevent MasterID from being set to 0
                masterid = slaveId

            if masterid not in self.motors_map:
                if slaveId not in self.motors_map:
                    return
                else:
                    masterid = slaveId

            RID = data[3]
            # Data returned by parameter read
            if is_in_ranges(RID):
                # uint32 type
                num = uint8s_to_uint32(data[4], data[5], data[6], data[7])
                self.motors_map[masterid].temp_param_dict[RID] = num

            else:
                # float type
                num = uint8s_to_float(data[4], data[5], data[6], data[7])
                self.motors_map[masterid].temp_param_dict[RID] = num

    def addMotor(self, Motor):
        """
        Add motor to motor control object
        :param Motor: Motor object
        """
        self.motors_map[Motor.SlaveID] = Motor
        if Motor.MasterID != 0:
            self.motors_map[Motor.MasterID] = Motor
        return True

    def __control_cmd(self, Motor, cmd: np.uint8):
        data_buf = np.array(
            [0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, cmd], np.uint8)
        self.__send_data(Motor.SlaveID, data_buf)

    def __send_data(self, motor_id, data):
        """
        Send data to motor
        :param motor_id:
        :param data:
        """
        self.send_data_frame[13] = motor_id & 0xff
        self.send_data_frame[14] = (motor_id >> 8) & 0xff  # id high 8 bits
        self.send_data_frame[21:29] = data
        self.serial_.write(bytes(self.send_data_frame.T))

    def __read_RID_param(self, Motor, RID):
        can_id_l = Motor.SlaveID & 0xff  # id low 8 bits
        can_id_h = (Motor.SlaveID >> 8) & 0xff  # id high 8 bits
        data_buf = np.array([np.uint8(can_id_l), np.uint8(
            can_id_h), 0x33, np.uint8(RID), 0x00, 0x00, 0x00, 0x00], np.uint8)
        self.__send_data(0x7FF, data_buf)

    def __write_motor_param(self, Motor, RID, data):
        can_id_l = Motor.SlaveID & 0xff  # id low 8 bits
        can_id_h = (Motor.SlaveID >> 8) & 0xff  # id high 8 bits
        data_buf = np.array([np.uint8(can_id_l), np.uint8(
            can_id_h), 0x55, np.uint8(RID), 0x00, 0x00, 0x00, 0x00], np.uint8)
        if not is_in_ranges(RID):
            # data is float
            data_buf[4:8] = float_to_uint8s(data)
        else:
            # data is int
            data_buf[4:8] = data_to_uint8s(int(data))
        self.__send_data(0x7FF, data_buf)

    def switchControlMode(self, Motor, ControlMode):
        """
        Switch motor control mode (requires firmware V5015 or above)
        :param Motor: Motor object
        :param ControlMode: Motor control mode (e.g.: MIT:Control_Type.MIT)
        """
        RID = 10
        self.__write_motor_param(Motor, RID, np.uint8(ControlMode))
        sleep(0.1)
        self.recv_set_param_data()
        if Motor.SlaveID in self.motors_map:
            if RID in self.motors_map[Motor.SlaveID].temp_param_dict:
                if self.motors_map[Motor.SlaveID].temp_param_dict[RID] == ControlMode:
                    return True
                else:
                    return False
            else:
                return False
        else:
            return False

    def save_motor_param(self, Motor):
        """
        Save all motor parameters
        :param Motor: Motor object
        """
        can_id_l = Motor.SlaveID & 0xff  # id low 8 bits
        can_id_h = (Motor.SlaveID >> 8) & 0xff  # id high 8 bits
        data_buf = np.array([np.uint8(can_id_l), np.uint8(
            can_id_h), 0xAA, 0x00, 0x00, 0x00, 0x00, 0x00], np.uint8)
        self.disable(Motor)  # before save disable the motor
        self.__send_data(0x7FF, data_buf)
        sleep(0.01)

    def change_limit_param(self, Motor_Type, PMAX, VMAX, TMAX):
        """
        Change motor PMAX / VMAX / TMAX
        :param Motor_Type:
        :param PMAX: motor PMAX
        :param VMAX: motor VMAX
        :param TMAX: motor TMAX
        """
        self.Limit_Param[Motor_Type][0] = PMAX
        self.Limit_Param[Motor_Type][1] = VMAX
        self.Limit_Param[Motor_Type][2] = TMAX

    def refresh_motor_status(self, Motor):
        """
        Get motor status
        """
        can_id_l = Motor.SlaveID & 0xff  # id low 8 bits
        can_id_h = (Motor.SlaveID >> 8) & 0xff  # id high 8 bits
        data_buf = np.array([np.uint8(can_id_l), np.uint8(
            can_id_h), 0xCC, 0x00, 0x00, 0x00, 0x00, 0x00], np.uint8)
        self.__send_data(0x7FF, data_buf)
        self.recv()  # receive the data from serial port

    def change_motor_param(self, Motor, RID, data):
        """
        Change motor parameter
        :param Motor: Motor object
        :param RID: Motor parameter
        :param data: Motor parameter value
        :return: True or False ,True means success, False means fail
        """
        self.__write_motor_param(Motor, RID, data)
        sleep(0.1)
        self.recv_set_param_data()
        if Motor.SlaveID in self.motors_map and RID in self.motors_map[Motor.SlaveID].temp_param_dict:
            if abs(self.motors_map[Motor.SlaveID].temp_param_dict[RID] - data) < 0.1:
                return True
            else:
                return False
        else:
            return False

    def read_motor_param(self, Motor, RID):
        """
        Read motor internal info (e.g., version)
        :param Motor: Motor object
        :param RID: Motor parameter
        :return: Motor parameter value
        """
        self.__read_RID_param(Motor, RID)
        sleep(0.08)
        self.recv_set_param_data()
        if Motor.SlaveID in self.motors_map:
            if RID in self.motors_map[Motor.SlaveID].temp_param_dict:
                return self.motors_map[Motor.SlaveID].temp_param_dict[RID]
            else:
                return None
        else:
            return None

    # -------------------------------------------------
    # Extract packets from serial data
    def __extract_packets(self, data):
        frames = []
        header = 0xAA  # Frame header
        tail = 0x55    # Frame tail
        frame_length = 16  # Frame length
        i = 0
        remainder_pos = 0

        while i <= len(data) - frame_length:
            if data[i] == header and data[i + frame_length - 1] == tail:
                frame = data[i:i + frame_length]
                frames.append(frame)
                i += frame_length
                remainder_pos = i
            else:
                i += 1
        self.data_save = data[remainder_pos:]
        return frames


# Limit value between min and max
def LIMIT_MIN_MAX(x, min, max):
    if x <= min:
        x = min
    elif x > max:
        x = max


# Convert float to unsigned integer
def float_to_uint(x: float, x_min: float, x_max: float, bits):
    LIMIT_MIN_MAX(x, x_min, x_max)
    span = x_max - x_min
    data_norm = (x - x_min) / span
    return np.uint16(data_norm * ((1 << bits) - 1))


# Convert unsigned integer to float
def uint_to_float(x: np.uint16, min: float, max: float, bits):
    span = max - min
    data_norm = float(x) / ((1 << bits) - 1)
    temp = data_norm * span + min
    return np.float32(temp)


# Convert float to 4 uint8
def float_to_uint8s(value):
    # Pack float into 4 bytes
    packed = pack('f', value)
    # Unpack bytes into 4 uint8 values
    return unpack('4B', packed)


# Convert data to 4 uint8
def data_to_uint8s(value):
    # Check if value is within uint32 range
    if isinstance(value, int) and (0 <= value <= 0xFFFFFFFF):
        # Pack uint32 into 4 bytes
        packed = pack('I', value)
    else:
        raise ValueError("Value must be an integer within the uint32 range")

    # Unpack bytes into 4 uint8 values
    return unpack('4B', packed)


# Check if the number is within the specified range
def is_in_ranges(number):
    """
    Check if the number is within uint32 range
    :param number:
    :return:
    """
    if (7 <= number <= 10) or (13 <= number <= 16) or (35 <= number <= 36):
        return True
    return False


# Convert 4 uint8 to uint32
def uint8s_to_uint32(byte1, byte2, byte3, byte4):
    # Pack 4 uint8 values into a uint32 (little-endian)
    packed = pack('<4B', byte1, byte2, byte3, byte4)
    # Unpack bytes to uint32
    return unpack('<I', packed)[0]


# Convert 4 uint8 to float
def uint8s_to_float(byte1, byte2, byte3, byte4):
    # Pack 4 uint8 values into a float (little-endian)
    packed = pack('<4B', byte1, byte2, byte3, byte4)
    # Unpack bytes to float
    return unpack('<f', packed)[0]


# Print data in hexadecimal
def print_hex(data):
    hex_values = [f'{byte:02X}' for byte in data]
    print(' '.join(hex_values))


# Get enum value by index
def get_enum_by_index(index, enum_class):
    try:
        return enum_class(index)
    except ValueError:
        return None


# Motor typeenum
class DM_Motor_Type(IntEnum):
    DM4310 = 0
    DM4310_48V = 1
    DM4340 = 2
    DM4340_48V = 3
    DM6006 = 4
    DM8006 = 5
    DM8009 = 6
    DM10010L = 7
    DM10010 = 8


# Motor variable enum
class DM_variable(IntEnum):
    UV_Value = 0    # Undervoltage threshold
    KT_Value = 1    # Torque constant
    OT_Value = 2    # Overtemperature threshold
    OC_Value = 3    # Overcurrent threshold
    ACC = 4         # Acceleration
    DEC = 5         # Deceleration
    MAX_SPD = 6     # Max speed
    MST_ID = 7      # Master ID
    ESC_ID = 8      # ESC ID
    TIMEOUT = 9     # Timeout
    CTRL_MODE = 10  # Control mode
    Damp = 11       # Damping
    Inertia = 12    # Inertia
    hw_ver = 13     # Hardware version
    sw_ver = 14     # Software version
    SN = 15         # Serial number
    NPP = 16        # Pole pairs
    Rs = 17         # Stator resistance
    LS = 18         # Stator inductance
    Flux = 19       # Flux
    Gr = 20         # Gear ratio
    PMAX = 21       # Max power
    VMAX = 22       # Max voltage
    TMAX = 23       # Max torque
    I_BW = 24       # Current bandwidth
    KP_ASR = 25     # Speed loop proportional gain
    KI_ASR = 26     # Speed loop integral gain
    KP_APR = 27     # Position loop proportional gain
    KI_APR = 28     # Position loop integral gain
    OV_Value = 29   # Overvoltage threshold
    GREF = 30       # Reference gain
    Deta = 31       # Increment
    V_BW = 32       # Voltage bandwidth
    IQ_c1 = 33      # Q-axis current compensation 1
    VL_c1 = 34      # Voltage compensation 1
    can_br = 35     # CAN baud rate
    sub_ver = 36    # Sub-version
    u_off = 50      # U-phase offset
    v_off = 51      # V-phase offset
    k1 = 52         # Coefficient 1
    k2 = 53         # Coefficient 2
    m_off = 54      # Magnetic offset
    dir = 55        # Direction
    p_m = 80        # Position mode
    xout = 81       # Output


# Control type enum
class Control_Type(IntEnum):
    MIT = 1         # MIT mode
    POS_VEL = 2     # Position-velocity mode
    VEL = 3         # Velocity mode
    Torque_Pos = 4  # Torque-position mode
