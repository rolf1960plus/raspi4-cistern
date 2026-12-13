#set(EMIL "main.cpp")
set(MAIN_INCLUDES "./")

add_executable(${EXECUTABLE_MAIN} main.cpp)

target_include_directories(${EXECUTABLE_MAIN} PUBLIC ${MAIN_INCLUDES})

# Linkeroption hinzufügen target_link_libraries(mein_programm wiringPi)
# target_link_libraries(${EXECUTABLE_MAIN} ${LIBRARY_TM137} ${LIBRARY_HCSR04} $(LIBRARY_TRAFFICLIGHT) wiringPi)
target_link_libraries(${EXECUTABLE_MAIN} ${LIBRARY_TM137}
                                         ${LIBRARY_HCSR04}
                                         ${LIBRARY_TRAFFICLIGHT}
                                         ${LIBRARY_UART0}
                                         ${LIBRARY_OLEDWHITE}
                                         wiringPi pthread)
