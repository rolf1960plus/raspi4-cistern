#include <stdint.h>
#include <stdlib.h>
#include <string.h> //memset()
#include <iostream>

#include "OLED_Show.h"

using namespace std;

/// @brief Konstruktor
OledShow::OledShow() {

  cout << "Create OledShow" << endl;

  uint16_t Imagesize = ((OLED_1in5_WIDTH%2==0)? (OLED_1in5_WIDTH/2): (OLED_1in5_WIDTH/2+1)) * OLED_1in5_HEIGHT;

  cout << "Create OledShow MainImage" << endl;
  if((MainImage = (uint8_t *)malloc(Imagesize)) == NULL) {
    cout << "Failed to apply for black memory" << endl;
    return;
  }
  cout << "Create OledShow MainImage2nd" << endl;
  if((MainImage2nd = (uint8_t *)malloc(Imagesize)) == NULL) {
    cout << "Failed to apply for black memory" << endl;
    return;
  }
  cout << "Create OledShow StatusImage" << endl;
  if((StatusImage = (uint8_t *)malloc(Imagesize)) == NULL) {
    cout << "Failed to apply for black memory" << endl;
    return;
  }
  cout << "Create OledShow InfoImage" << endl;
  if((InfoImage = (uint8_t *)malloc(Imagesize)) == NULL) {
    cout << "Failed to apply for black memory" << endl;
    return;
  }

  oDisp.NewImage(MainImage, OLED_1in5_WIDTH, OLED_1in5_HEIGHT, 0, BLACK);
  oDisp.NewImage(MainImage2nd, OLED_1in5_WIDTH, OLED_1in5_HEIGHT, 0, BLACK);
  oDisp.NewImage(StatusImage, OLED_1in5_WIDTH, OLED_1in5_HEIGHT, 0, BLACK);
  oDisp.NewImage(InfoImage, OLED_1in5_WIDTH, OLED_1in5_HEIGHT, 0, BLACK);
  oDisp.SetScale(16);

  oDisp.SelectImage(MainImage);
  oDisp.SetWindow(1, 1, 128, 128);
  oDisp.DrawRectangle(1,1,127,127,WHITE, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);

  oDisp.SelectImage(MainImage2nd);
  oDisp.SetWindow(1, 1, 128, 128);
  oDisp.DrawRectangle(1,1,127,127,WHITE, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);

  oDisp.SelectImage(StatusImage);
  oDisp.SetWindow(1, 1, 128, 128);
  oDisp.DrawRectangle(1,1,127,127,WHITE, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);

  oDisp.SelectImage(InfoImage);
  oDisp.SetWindow(1, 1, 128, 128);
  oDisp.DrawRectangle(1,1,127,127,WHITE, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);

  oDisp.Display(MainImage);
}

/// @brief Destruktor
OledShow::~OledShow() {
  if (MainImage != nullptr) {
    free(MainImage);
    MainImage = nullptr;
  }
  if (MainImage2nd != nullptr) {
    free(MainImage2nd);
    MainImage2nd = nullptr;
  }
  if (StatusImage != nullptr) {
    free(StatusImage);
    StatusImage = nullptr;
  }
  if (InfoImage != nullptr) {
    free(InfoImage);
    InfoImage = nullptr;
  }
  // todo
}

/// @brief Info Display wählen
/// @param AvailableScreens
bool OledShow::select(AvailableScreens eScreen) {
  switch (eScreen) {
    case eMainScreen:
      oDisp.SelectImage(MainImage);
    break;
    case eMainScreen2nd:
      oDisp.SelectImage(MainImage2nd);
    break;
    case eStatusScreen:
      oDisp.SelectImage(StatusImage);
    break;
    case eInfoScreen:
      oDisp.SelectImage(InfoImage);
    break;
    default:
      cout << "Screen not avail" << endl;
      return false;
    break;
  }
  return true;
}

/// @brief Info Display wählen
/// @param AvailableScreens
bool OledShow::Show(AvailableScreens eScreen) {
  switch (eScreen) {
    case eMainScreen:
      oDisp.Display(MainImage);
    break;
    case eMainScreen2nd:
      oDisp.Display(MainImage2nd);
    break;
    case eStatusScreen:
      oDisp.Display(StatusImage);
    break;
    case eInfoScreen:
      oDisp.Display(InfoImage);
    break;
    default:
      cout << "Screen not avail" << endl;
      return false;
    break;
  }
  return true;
}

//    x ----->
//    -----------------------------------
//  y | 0 ....                       128
//  | |
//  | |
//  v |
//    |
//    :
//    |
//    |
//    | 128
//    -----------------------------------

/// @brief
/// @param iXp
/// @param iYp
/// @param iDistance
void OledShow::WriteValue(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint32_t iValue) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawString(iXp,iYp, "          ", &Font16, BLACK, WHITE );
  oDisp.DrawNum(iXp, iYp, iValue, &Font16, 1, WHITE, BLACK );
  //oDisp.Display(MainImage);
}

/// @brief
/// @param iXp
/// @param iYp
/// @param iDistance
void OledShow::WriteValue12(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint32_t iValue) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawString(iXp,iYp, "      ", &Font12, BLACK, WHITE );
  oDisp.DrawNum(iXp, iYp, iValue, &Font12, 1, WHITE, BLACK );
  //oDisp.Display(MainImage);
}

/// @brief
/// @param iXp
/// @param iYp
/// @param pString
void OledShow::Write(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, const char* pString) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawString(iXp,iYp, pString, &Font16, BLACK, WHITE );
  //oDisp.Display(MainImage);
}

/// @brief
/// @param iXp
/// @param iYp
/// @param pString
void OledShow::Write8(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, const char* pString) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawString(iXp,iYp, pString, &Font8, BLACK, WHITE );
  //oDisp.Display(MainImage);
}

/// @brief
/// @param iXp
/// @param iYp
/// @param pString
void OledShow::Write12(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, const char* pString) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawString(iXp,iYp, pString, &Font12, BLACK, WHITE );
  //oDisp.Display(MainImage);
}


/// @brief
/// @param eScreen
/// @param iXp
/// @param iYp
void OledShow::DrawPoint(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawPoint(iXp, iYp, WHITE, DOT_PIXEL_1X1,DOT_FILL_AROUND);
}

/// @brief Linie zeichnen
/// @param eScreen
/// @param iXp
/// @param iYp
/// @param iXpEnd
/// @param iYpEnd
void OledShow::DrawLine(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint16_t iXpEnd, uint16_t iYpEnd) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawLine(iXp, iYp, iXpEnd, iYpEnd, WHITE, DOT_PIXEL_1X1,LINE_STYLE_SOLID);
}

/// @brief Techteck zeichnen
/// @param eScreen
/// @param iXp
/// @param iYp
/// @param iXpEnd
/// @param iYpEnd
void OledShow::DrawRectangle(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint16_t iXpEnd, uint16_t iYpEnd) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawRectangle(iXp, iYp, iXpEnd, iYpEnd, WHITE, DOT_PIXEL_1X1,DRAW_FILL_FULL);
}

/// @brief Techteck zeichnen
/// @param eScreen
/// @param iXp
/// @param iYp
/// @param iXpEnd
/// @param iYpEnd
void OledShow::ClearRectangle(AvailableScreens eScreen, uint16_t iXp, uint16_t iYp, uint16_t iXpEnd, uint16_t iYpEnd) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawRectangle(iXp, iYp, iXpEnd, iYpEnd, BLACK, DOT_PIXEL_1X1,DRAW_FILL_FULL);
}

/// @brief Kreis zeichnen
/// @param eScreen
/// @param iXpCenter
/// @param iYpCenter
/// @param iRadius
void OledShow::DrawCircle(AvailableScreens eScreen, uint16_t iXpCenter, uint16_t iYpCenter, uint16_t iRadius) {
  if(select(eScreen) == false)
    return;
  oDisp.DrawCircle(iXpCenter, iYpCenter, iRadius, WHITE, DOT_PIXEL_1X1, DRAW_FILL_FULL);
}
