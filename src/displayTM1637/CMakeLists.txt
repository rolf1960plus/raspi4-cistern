set(LIBRARY_SOURCES
    "TM1637Display.cpp")
set(LIBRARY_HEADERS
    "TM1637Display.h")

add_library(${LIBRARY_HCSR04} STATIC
    ${LIBRARY_SOURCES}
    ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_HCSR04} PUBLIC
    "./"
    "${CMAKE_BINARY_DIR}/configured_files/include")
