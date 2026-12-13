// Header ...
extern "C" {
  #include "GUI_BMPfile.h"
  #include "OLED_1in5.h"
}

#include "GUI_Paint.h"

#ifndef __OLEDTESTALL__
#define __OLEDTESTALL__

class OledTestAll {

  public:
    void Oled_Test_All(void);
    OledTestAll();
    ~OledTestAll();

    void OLED_Init(void);
    void OLED_Neu(int iDistance);

  protected:

  private:
    uint8_t *BlackImage;

};
#endif  // __OLEDTESTALL__
