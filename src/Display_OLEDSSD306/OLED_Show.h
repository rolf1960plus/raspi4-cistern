#ifndef __OLED_SHOW_H__
#define __OLED_SHOW_H__

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "OLED_Paint.h"


class OledShow {

    public:
      enum AvailableScreens {
        eMainScreen,        // MainImage / to show Pressure measurement
        eMainScreen2nd,     // MainImage / to show Ultra measurement
        eStatusScreen,      // StatusImage
        eInfoScreen,        // InfoImage
        eMaxScreen,         // no screen
      };
       OledShow();
      ~OledShow();

      bool Show(AvailableScreens eScreen);
      void WriteValue(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint32_t iDistance);
      void WriteValue12(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint32_t iDistance);
      void Write(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, const char* pString);
      void Write8(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, const char* pString);
      void Write12(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, const char* pString);

      void DrawPoint(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp);
      void DrawLine(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint16_t iXpEnd, uint16_t iYpEnd);
      void DrawRectangle(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint16_t iXpEnd, uint16_t iYpEnd);
      void ClearRectangle(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint16_t iXpEnd, uint16_t iYpEnd);
      void DrawCircle(AvailableScreens eScreen, uint16_t iXpCenter, uint16_t iYpCenter, uint16_t iRadius);

    protected:
      bool select(AvailableScreens eScreen);

    private:
      OledPaint oDisp;
      uint8_t *MainImage;
      uint8_t *MainImage2nd;
      uint8_t *StatusImage;
      uint8_t *InfoImage;

};

#endif
