# Cross-compile toolchain for 32-bit Linux target
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR i686)

# Toolchain paths
set(TOOLCHAIN_PREFIX "C:/Program Files (x86)/neuromeka/NRMKPlatformPC2/Drivers/i686-unknown-linux-gnu")
set(TOOLCHAIN_BIN "${TOOLCHAIN_PREFIX}/bin")

# Compilers
set(CMAKE_C_COMPILER "${TOOLCHAIN_BIN}/i686-unknown-linux-gnu-gcc.exe")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_BIN}/i686-unknown-linux-gnu-g++.exe")

# Sysroot
set(CMAKE_SYSROOT "${TOOLCHAIN_PREFIX}/i686-unknown-linux-gnu/sysroot")
set(CMAKE_FIND_ROOT_PATH "${CMAKE_SYSROOT}")

# Search settings
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
