#include "OLED_BMPfile.h"
#include "OLED_Paint.h"

#include <fcntl.h>
#include <string>
#include <signal.h>
#include <iostream>

OledBmp::OledBmp() {
}
OledBmp::~OledBmp() {
}

uint8_t OledBmp::GUI_ReadBmp(const char *path, uint16_t Xstart, uint16_t Ystart) {
  std::cout << "GUI_ReadBmp - not implemented" << std::endl;
  return 0;
}
uint8_t OledBmp::GUI_ReadBmp_4Gray(const char *path, uint16_t Xstart, uint16_t Ystart) {
  std::cout << "GUI_ReadBmp_4Gray - not implemented" << std::endl;
  return 0;
}

uint8_t OledBmp::GUI_ReadBmp_16Gray(const char *path, uint16_t Xstart, uint16_t Ystart) {
  std::cout << "GUI_ReadBmp_16Gray - not implemented" << std::endl;
  return 0;
}

uint8_t OledBmp::GUI_ReadBmp_65K(const char *path, uint16_t Xstart, uint16_t Ystart) {
  std::cout << "GUI_ReadBmp_65K - not implemented" << std::endl;
  return 0;
}

uint8_t OledBmp::GUI_ReadBmp_RGB_7Color(const char *path, uint16_t Xstart, uint16_t Ystart) {
  std::cout << "GUI_ReadBmp_RGB_7Color - not implemented" << std::endl;
  return 0;
}
