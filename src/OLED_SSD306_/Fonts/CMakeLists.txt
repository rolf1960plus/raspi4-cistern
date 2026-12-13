set(LIBRARY_SOURCES
    "font8.c"
    "font12.c"
    "font16.c"
    "font20.c"
    "font24.c" )
set(LIBRARY_HEADERS
    "fonts.h" )

add_library(${LIBRARY_OLEDFONTS} STATIC
    ${LIBRARY_SOURCES}
    ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_OLEDFONTS} PUBLIC
    "./"
    "${CMAKE_BINARY_DIR}/configured_files/include")
