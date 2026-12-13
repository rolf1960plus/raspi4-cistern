set(LIBRARY_SOURCES
    "serialIfc.cpp")
set(LIBRARY_HEADERS
    "serialIfc.h")

add_library(${LIBRARY_UART0} STATIC
    ${LIBRARY_SOURCES}
    ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_UART0} PUBLIC
    "./"
    "${CMAKE_BINARY_DIR}/configured_files/include")
