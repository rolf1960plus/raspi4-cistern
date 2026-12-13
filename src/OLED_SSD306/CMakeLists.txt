set(LIBRARY_SOURCES "OLED_Test.cpp" "DEV_Config.c" "GUI_BMPfile.c" "GUI_Paint.c" "OLED_1in5.c"
                    "Fonts/font8.c" "Fonts/font12.c" "Fonts/font16.c" "Fonts/font20.c" "Fonts/font24.c" )
set(LIBRARY_HEADERS "OLED_Test.h"   "DEV_Config.h" "GUI_BMPfile.h" "GUI_Paint.h" "OLED_1in5.h" "Fonts/fonts.h")

add_library(${LIBRARY_OLEDWHITE} STATIC
  ${LIBRARY_SOURCES}
  ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_OLEDWHITE} PUBLIC
"./"
"${CMAKE_BINARY_DIR}/configured_files/include")
