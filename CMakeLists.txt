cmake_minimum_required(VERSION 3.18)

project(CppProjectTemplate VERSION 1.0.0 LANGUAGES C CXX)

# Bibliotheken fuer Raspberry Pi Zero W
if(CMAKE_CROSSCOMPILING)
    set(ZERO_ROOT
        "/home/rolfgrimm/toolchains/zero-sysroot"
    )
    include_directories(BEFORE
        "${ZERO_ROOT}/usr/local/include"
    )
    link_directories(BEFORE
        "${ZERO_ROOT}/usr/local/lib"
    )
endif()

# Compiler Options
set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

# include_directories(${CMAKE_SOURCE_DIR}/src/OLED_SSD306)
set(LIBRARY_DISPOLED dispoled)
set(LIBRARY_TOOLS tools)
set(EXECUTABLE_MAIN ControlLevel)

add_subdirectory(configured)
add_subdirectory(src)
add_subdirectory(app)
