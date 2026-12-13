#ifndef __CCFILEHANDLE_H__
#define __CCFILEHANDLE_H__

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>


class FileHandler {
  public:
    FileHandler(const std::string& strFilePath);
    ~FileHandler();
    int16_t readkeydata(const std::string& strKey);

  protected:

  private:
    std::string trim(const std::string& str);
    std::string file_path_;
};
#endif  // __CCFILEHANDLE_H__
