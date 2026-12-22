# Zielsystem
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

# ARMv6 Cross-Compiler
set(TOOLCHAIN_PATH
    "/home/rolfgrimm/toolchains/x-tools/armv6-rpi-linux-gnueabihf/bin"
)

set(CMAKE_C_COMPILER
    "${TOOLCHAIN_PATH}/armv6-rpi-linux-gnueabihf-gcc"
)

set(CMAKE_CXX_COMPILER
    "${TOOLCHAIN_PATH}/armv6-rpi-linux-gnueabihf-g++"
)

# ARMv6
set(CMAKE_C_FLAGS_INIT "-march=armv6")
set(CMAKE_CXX_FLAGS_INIT "-march=armv6")

# Zielsystem-Bibliotheken
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
