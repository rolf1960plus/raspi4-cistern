set(LIBRARY_SOURCES
    "libHCSR04.cpp")
set(LIBRARY_HEADERS
    "libHCSR04.h")

add_library(${LIBRARY_TM137} STATIC
    ${LIBRARY_SOURCES}
    ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_TM137} PUBLIC
    "./"
    "${CMAKE_BINARY_DIR}/configured_files/include")
