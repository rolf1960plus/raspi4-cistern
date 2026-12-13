set(LIBRARY_SOURCES "OLED_Show.cpp" "OLED_BMPfile.cpp" "OLED_Paint.cpp"
                    "Fonts/font8.c" "Fonts/font12.c" "Fonts/font16.c" "Fonts/font20.c" "Fonts/font24.c")
set(LIBRARY_HEADERS "OLED_Show.h" "OLED_BMPfile.h" "OLED_Paint.h" "Fonts/fonts.h")

add_library(${LIBRARY_DISPOLED} STATIC
  ${LIBRARY_SOURCES}
  ${LIBRARY_HEADERS})
target_include_directories(${LIBRARY_DISPOLED} PUBLIC
  "./"
  "${CMAKE_BINARY_DIR}/configured_files/include")
