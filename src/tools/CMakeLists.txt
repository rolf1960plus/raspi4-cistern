set(LIBRARY_SOURCES
    "CcHandleFile.cpp" "CcUltrasonic.cpp" "CcTrafficLight.cpp" "CcLedAndBtns.cpp" "CcADS1115_pi.cpp" )
set(LIBRARY_HEADERS
    "CcHandleFile.h" "CcUltrasonic.h" "CcTrafficLight.h" "CcLedAndBtns.h" "CcADS1115_pi.h")

add_library(${LIBRARY_TOOLS} STATIC
    ${LIBRARY_SOURCES}
    ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_TOOLS} PUBLIC
    "./"
    "${CMAKE_BINARY_DIR}/configured_files/include")
