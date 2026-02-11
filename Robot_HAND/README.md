# Robot HAND Control System

2025 Neuromeka Internship Project - KISTAR Hand Control with GRPC

## Overview

This project provides a comprehensive control system for KISTAR robotic hand using gRPC-based client-server communication and CAN bus protocol. It supports both pre-defined gestures and individual finger control through multiple motion execution modes.

## Project Structure

```
Robot_HAND/
├── test_GRPC/                    # gRPC server implementation (verified through testing)
│   ├── hand_server.py            # Main gRPC server
│   ├── hand_server_Voltage.py    # Voltage control mode variant
│   ├── hand_client.py            # gRPC client example
│   ├── hand_control.proto        # gRPC service definition
│   ├── pcan_handler.py           # CAN communication handler
│   ├── read_gesture.py           # Gesture management
│   ├── debug.py                  # Debugging utilities
│   ├── gestures.json             # Gesture database
│   └── StateTable.png            # State machine diagram
│
├── test_Hand/                    # Local state machine control (CAN-based)
│   ├── StateMachine_Hand.py      # Main state machine implementation
│   ├── pcan_handler.py           # CAN communication handler
│   ├── read_gesture.py           # Gesture management
│   ├── test_pcan_handler.py      # CAN communication test
│   └── gestures.json             # Gesture database
│
├── JoyStick/                     # Joystick control support (completed)
│   ├── End_effect/
│   └── Joystick_Test/
│
├── Robot_Hand_BaisicMotion.pdf   # Basic hand motion documentation
└── README.md                      # This file
```

## Hardware Components

- KISTAR HAND robotic hand
- 16 motors (4 fingers x 4 joints per finger)
- PCAN-USB interface for CAN communication

## Software Requirements

```bash
pip install python-can
pip install grpcio
pip install grpcio-tools
pip install keyboard
```

## Usage

### Option 1: gRPC Server (Recommended)

```bash
cd test_GRPC
python hand_server.py
```

Connect client from another terminal:
```bash
python hand_client.py
```

### Option 2: Local State Machine Control

```bash
cd test_Hand
python StateMachine_Hand.py
```

Controls:
- 1-N: Select gesture
- Enter: Execute motion / Repeat
- r: Return to initial position
- Esc: Emergency stop
- 0: Exit program

<p align="center">
<img src="./StateTable.png", height="400x", width="800px">
<p>

## Gesture System

The system includes 7+ pre-defined gestures:
- Initial (default open position)
- Side Grasp
- Top Grasp
- Pinch 2-point
- Pinch 3-point
- Card Grasp
- Push
- Hook

Each gesture includes optional "ready" pose (preparation position) and "set" pose (final position).

Gestures are stored in JSON format with motor positions for each finger:
```json
{
  "gesture_name": {
    "ready": { "2": [...], "3": [...], "4": [...], "5": [...] },
    "set": { "2": [...], "3": [...], "4": [...], "5": [...] }
  }
}
```

Motor IDs: 2=Thumb, 3=Index, 4=Middle, 5=Ring

## Architecture

### test_GRPC
- Server-driven state machine with bidirectional streaming
- gRPC for distributed control
- Tested and validated motion implementation

### test_Hand
- Local control via state machine
- Direct CAN communication
- Keyboard-based interaction

Both implementations support:
- Low-pass filtering for smooth motion
- Convergence detection
- Emergency stop functionality
- CAN bus communication with PCAN interface

## Important Cautions

### 1. Mode Switching Protocol: Servo OFF & Input Buffer Clear

**Problem:** When switching from Position mode to Voltage mode, residual values in the input buffer can be directly applied to the motors. If MAX Voltage is commanded, the hand may jerk violently or suffer permanent damage.

**Solution:**
1. Send servo OFF command
2. Clear input buffer
3. Switch control mode
4. Enable servo and execute new mode commands

**Critical:** Always follow this exact sequence, especially when transitioning to Voltage control mode. Failure to clear the buffer is a leading cause of hardware failure.

### 2. Feedback Data Limitation

**Current Implementation:** The hand firmware returns **Position feedback only** after each command execution.

**Missing Feedback Parameters:**
- Angular velocity (각속도)
- Current/torque (전류)
- Other sensor readings

**Action Required:** Request firmware enhancement from Dr. Park Sung-woo (KIST) to enable continuous feedback of velocity, current, and additional sensor data alongside position feedback.

### 3. Joint 1 Disturbance Application - Handle with Extreme Care

**Warning:** Joint 1 (base joint) has significantly higher moment of inertia and load capacity than other joints. Disturbance application can cause rapid damage.

**Recommended Practices:**
- Apply disturbance forces gradually (start with small magnitudes)
- Monitor for unusual vibration or audible signs of stress
- Stop immediately if abnormal behavior is detected
- Joint 1 is more susceptible to mechanical failure under load than other joints

## Documentation

Refer to `Robot_Hand_BaisicMotion.pdf` for detailed information on basic hand motions including grasp, pinch, and other manipulation primitives.

## Current Status

- test_GRPC: Complete
- test_Hand: Complete
- JoyStick support: Complete
- Documentation: Basic

## Authors

2025 Neuromeka Internship Kim Yejoon
