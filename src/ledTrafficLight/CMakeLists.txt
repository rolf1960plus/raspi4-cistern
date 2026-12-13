set(LIBRARY_SOURCES
    "LedTrafficLight.cpp")
set(LIBRARY_HEADERS
    "LedTrafficLight.h")

add_library(${LIBRARY_TRAFFICLIGHT} STATIC
    ${LIBRARY_SOURCES}
    ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_TRAFFICLIGHT} PUBLIC
    "./"
    "${CMAKE_BINARY_DIR}/configured_files/include")
