#set(EMIL "main.cpp")
set(MAIN_INCLUDES "./")

add_executable(${EXECUTABLE_MAIN} main.cpp)

target_include_directories(${EXECUTABLE_MAIN} PUBLIC ${MAIN_INCLUDES})

# Linkeroption hinzufügen target_link_libraries(mein_programm wiringPi)
# target_link_libraries(${EXECUTABLE_MAIN} ${LIBRARY_TM137} ${LIBRARY_HCSR04} $(LIBRARY_TRAFFICLIGHT) wiringPi)
target_link_libraries(${EXECUTABLE_MAIN}
    ${LIBRARY_OLEDFONTS}
    ${LIBRARY_DISPOLED}
    ${LIBRARY_TOOLS}
    wiringPi
    pthread
)

# Zusaetzliche Bibliotheken
if(CMAKE_CROSSCOMPILING)

    set(ZERO_LIB
        "/home/rolfgrimm/toolchains/zero-sysroot/lib/arm-linux-gnueabihf"
    )

    target_link_libraries(${EXECUTABLE_MAIN}
        "${ZERO_LIB}/libm.so.6"
        "${ZERO_LIB}/libcrypt.so.1"
    )

else()

    target_link_libraries(${EXECUTABLE_MAIN}
        m
        crypt
    )

endif()
# C++ Standardbibliothek fuer Zero W statisch linken
if(CMAKE_CROSSCOMPILING)
    target_link_options(${EXECUTABLE_MAIN} PRIVATE
        -static-libstdc++
    )
endif()