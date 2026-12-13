cmake_minimum_required(VERSION 3.18)

project(CppProjectTemplate VERSION 1.0.0 LANGUAGES C CXX)

# Compiler Options
set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

include_directories(${CMAKE_SOURCE_DIR}/src/OLED_SSD306)
include_directories(${CMAKE_SOURCE_DIR}/src/OLED_SSD306/Fonts)
# include_directories(${CMAKE_SOURCE_DIR}/src/OLED_SSD306/pic)

set(LIBRARY_TM137 TM137lib)
set(LIBRARY_HCSR04 HCSR04lib)
set(LIBRARY_TRAFFICLIGHT LedTrafficLightlib)
set(LIBRARY_UART0 uartlib)
set(LIBRARY_OLEDWHITE oledwhite)

set(EXECUTABLE_MAIN ControlLevel)

add_subdirectory(configured)
add_subdirectory(src)
add_subdirectory(app)



#add_library(${LIBRARY_TM137} TM1637Display.cpp)
#add_library(${LIBRARY_HCSR04} libHCSR04.cpp)

#add_executable(${EXECUTABLE_MAIN} main.cpp)

# Linkeroption hinzufügen target_link_libraries(mein_programm wiringPi)
#target_link_libraries(${EXECUTABLE_MAIN} ${LIBRARY_TM137} ${LIBRARY_HCSR04} wiringPi)
