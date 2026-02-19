else if (name == "SSER") {  // TODO: 모델명 변경
    RobotParameters _param{
        name,

        // --------------------------
        // MDH parameters (DOF=6)
        // --------------------------
        // MDH a [m]
        {0.0, 0.0, 0.6, 0.0, 0.0, 0.0},
        // MDH alpha [rad]
        {0.0, M_PI_2, 0.0, M_PI_2, M_PI_2, -M_PI_2},
        // MDH d0 [m]
        {0.128, 0.0, 0.0, 0.518, 0.0, 0.096},
        // MDH theta0 [rad]
        {0.0, M_PI_2, M_PI_2, M_PI, 0.0, 0.0},

        // --------------------------
        // Link inertial parameters (LinkNum = 7 = DOF+1)
        // Base frame 기준 COM, CoM 기준 inertia (Lxx..)
        // 마지막 링크(툴/플랜지 placeholder)는 tiny mass로 처리
        // --------------------------
        // link_mass [kg]
        { 3.62505450, 1.24040772, 6.79172314, 1.00161654, 0.67772011, 0.83561210, 1e-6 },

        // link_com [m] (Base frame)
        {{
            {-0.05690135,  0.00000947, -0.07414305},  // Base
            { 0.00003873, -0.00549842,  0.09387829},  // L1
            {-0.03479384, -0.03320999,  0.39391920},  // L2
            { 0.00002888, -0.00286260,  0.79901209},  // L3-R1
            {-0.00732333, -0.00117202,  1.08735129},  // L4
            {-0.00001676,  0.00072569,  1.29257007},  // L5-R1
            { 0.0,         0.0,         0.0       }   // Tool placeholder
        }},

        // Inertia about COM, expressed in Base frame [kg*m^2]
        // Ixx
        { 0.02277391, 0.00450340, 0.18997448, 0.00228337, 0.00967076, 0.00124005, 0.0 },
        // Iyy
        { 0.02672113, 0.00525543, 0.19251589, 0.00226212, 0.00942238, 0.00127469, 0.0 },
        // Izz
        { 0.01608122, 0.00215992, 0.01790496, 0.00088032, 0.00059526, 0.00046448, 0.0 },
        // Ixy
        { 0.00001102, 0.00000031,-0.00195955,-0.00000112, 0.00000019, 0.00000011, 0.0 },
        // Iyz
        {-0.00000766,-0.00031995,-0.00404663, 0.00004526, 0.00007454,-0.00007440, 0.0 },
        // Ixz
        { 0.00027241, 0.00000125, 0.00292497,-0.00000281,-0.00030659, 0.00000106, 0.0 },

        // --------------------------
        // Kinematic tree / joint types
        // --------------------------
        // parent (DOF=6): typical serial chain
        {-1, 0, 1, 2, 3, 4},

        // jointType (DOF=6)
        { NRMKFoundation::JOINTTYPE::MDH_REVOLUTE,
          NRMKFoundation::JOINTTYPE::MDH_REVOLUTE,
          NRMKFoundation::JOINTTYPE::MDH_REVOLUTE,
          NRMKFoundation::JOINTTYPE::MDH_REVOLUTE,
          NRMKFoundation::JOINTTYPE::MDH_REVOLUTE,
          NRMKFoundation::JOINTTYPE::MDH_REVOLUTE },

        // --------------------------
        // Pose presets [deg]
        // --------------------------
        // TODO: 홈/패킹 포즈 정해야함
        {0.0, 0.0, 0.0, 0.0, 0.0, 0.0},   // homePose
        {0.0, 0.0, 0.0, 0.0, 0.0, 0.0},   // packPose

        // --------------------------
        // Joint limits [deg], [deg/s], [Nm]
        // --------------------------
        {-180.0, -90.0, -160.0, -180.0, -140.0, -180.0}, // jointPosMin
        { 180.0,  80.0,  130.0,  180.0,  120.0,  180.0}, // jointPosMax

        
        {180.0, 180.0, 180.0, 180.0, 180.0, 180.0},      // jointVelBound [deg/s]
        { 40.0,  40.0,  40.0,  40.0,  40.0,  40.0},       // jointVelFricCompBound [deg/s] (예시)

        //
        { 108.0, 108.0, 75.6, 10.0, 10.0, 10.0 },       // jointTorBound [Nm]  보수 보정값 0.9 scaling 적용.

        // --------------------------
        // Payload & brake
        // --------------------------
        0.0,                      // payLoad [kg]  TODO
        BrakeControlStyle::UNAVAILABLE, // TODO: 브레이크 어떻게 적용? GSA56은 없음. CONCURRENT/INDIVIDUAL로

        // --------------------------
        // Direction (DOF=6)
        // --------------------------
        {1, -1, 1, 1, 1, 1},

        // --------------------------
        // ServoParam (DOF=6): {gearRatio, ppr, ratedTorque, torqueScale}
        // --------------------------
        {{
            // 1-3축 JD10
            {18.0, 1048576U, 2.222, 1000.0},
            {18.0, 1048576U, 2.222, 1000.0},
            {12.6, 1048576U, 2.222, 1000.0},

            // 4-6축 GSA56
            {1.0, 0, 0, 0},
            {1.0, 0, 0, 0},
            {1.0, 0, 0, 0}
        }},
    };

    // Sensorless compliance gain default (필요 시)
    _param.mhg = std::array<double, NRMK::MAX_NUM_JOINTS>{1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    // Self-collision ignore mask (미정이면 0으로 두는 게 안전)
    _param.selfCollisionIgnoreMask = std::array<uint64_t, NRMK::MAX_NUM_BODIES>{
        0,0,0,0,0,0,0
    };

    params = _param;
}
