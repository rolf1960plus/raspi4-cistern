#ifndef __GUI_PAINT_H__
#define __GUI_PAINT_H__

#include <wiringPi.h>
#include <wiringPiSPI.h>
#include <wiringPiI2C.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>

#ifdef __cplusplus
  extern "C" {
    #include "Fonts/fonts.h"
  }
#endif
#define OLED_1in5_WIDTH  128 //OLED width
#define OLED_1in5_HEIGHT 128 //OLED height

#define USE_WIRINGPI_LIB
#define USE_SPI           1
#define USE_IIC           0

//WIPI
#define OLED_CS         10
#define OLED_RST        2
#define OLED_DC         6

typedef struct {
  uint8_t  *Image;
  uint16_t Width;
  uint16_t Height;
  uint16_t WidthMemory;
  uint16_t HeightMemory;
  uint16_t Color;
  uint16_t Rotate;
  uint16_t Mirror;
  uint16_t WidthByte;
  uint16_t HeightByte;
  uint16_t Scale;
} PAINT;
extern PAINT Paint;

#define ROTATE_0            0
#define ROTATE_90           90
#define ROTATE_180          180
#define ROTATE_270          270

typedef enum {
  MIRROR_NONE  = 0x00,
  MIRROR_HORIZONTAL = 0x01,
  MIRROR_VERTICAL = 0x02,
  MIRROR_ORIGIN = 0x03,
} MIRROR_IMAGE;
#define MIRROR_IMAGE_DFT MIRROR_NONE

#define WHITE          0xFFFF
#define BLACK          0x0000
#define BLUE           0x001F
#define BRED           0XF81F
#define GRED           0XFFE0
#define GBLUE          0X07FF
#define RED            0xF800
#define MAGENTA        0xF81F
#define GREEN          0x07E0
#define CYAN           0x7FFF
#define YELLOW         0xFFE0
#define BROWN          0XBC40
#define BRRED          0XFC07
#define GRAY           0X8430

#define IMAGE_BACKGROUND    WHITE
#define FONT_FOREGROUND     BLACK
#define FONT_BACKGROUND     WHITE

typedef enum {
  DOT_PIXEL_1X1  = 1,	// 1 x 1
  DOT_PIXEL_2X2  , 		// 2 X 2
  DOT_PIXEL_3X3  ,		// 3 X 3
  DOT_PIXEL_4X4  ,		// 4 X 4
  DOT_PIXEL_5X5  , 		// 5 X 5
  DOT_PIXEL_6X6  , 		// 6 X 6
  DOT_PIXEL_7X7  , 		// 7 X 7
  DOT_PIXEL_8X8  , 		// 8 X 8
} DOT_PIXEL;
#define DOT_PIXEL_DFT  DOT_PIXEL_1X1  //Default dot pilex

typedef enum {
  DOT_FILL_AROUND  = 1,		// dot pixel 1 x 1
  DOT_FILL_RIGHTUP  , 		// dot pixel 2 X 2
} DOT_STYLE;
#define DOT_STYLE_DFT  DOT_FILL_AROUND  //Default dot pilex

typedef enum {
  LINE_STYLE_SOLID = 0,
  LINE_STYLE_DOTTED,
} LINE_STYLE;

typedef enum {
  DRAW_FILL_EMPTY = 0,
  DRAW_FILL_FULL,
} DRAW_FILL;

typedef struct {
  uint16_t Year;  //0000
  uint8_t  Month; //1 - 12
  uint8_t  Day;   //1 - 30
  uint8_t  Hour;  //0 - 23
  uint8_t  Min;   //0 - 59
  uint8_t  Sec;   //0 - 59
} PAINT_TIME;
extern PAINT_TIME sPaint_time;


class OledPaint {

  public:
    OledPaint();
    ~OledPaint();

    void Paint_NewImage(uint8_t *image, uint16_t Width, uint16_t Height, uint16_t Rotate, uint16_t Color);
    void Paint_SelectImage(uint8_t *image);
    void Paint_SetRotate(uint16_t Rotate);
    void Paint_SetMirroring(uint8_t mirror);
    void Paint_SetPixel(uint16_t Xpoint, uint16_t Ypoint, uint16_t Color);
    void Paint_SetScale(uint8_t scale);

    void Paint_XL(void);
    void Paint_Clear(uint16_t Color);
    void Paint_ClearWindows(uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend, uint16_t Color);

    //Drawing
    void Paint_DrawPoint(uint16_t Xpoint, uint16_t Ypoint, uint16_t Color, DOT_PIXEL Dot_Pixel, DOT_STYLE Dot_FillWay);
    void Paint_DrawLine(uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend, uint16_t Color, DOT_PIXEL Line_width, LINE_STYLE Line_Style);
    void Paint_DrawRectangle(uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend, uint16_t Color, DOT_PIXEL Line_width, DRAW_FILL Draw_Fill);
    void Paint_DrawCircle(uint16_t X_Center, uint16_t Y_Center, uint16_t Radius, uint16_t Color, DOT_PIXEL Line_width, DRAW_FILL Draw_Fill);

    //Display string
    void Paint_DrawChar(uint16_t Xstart, uint16_t Ystart, const char Acsii_Char, sFONT* Font, uint16_t Color_Foreground, uint16_t Color_Background);
    void Paint_DrawString(uint16_t Xstart, uint16_t Ystart, const char * pString, sFONT* Font, uint16_t Color_Foreground, uint16_t Color_Background);
    void Paint_DrawNum(uint16_t Xpoint, uint16_t Ypoint, double Nummber, sFONT* Font, uint16_t Digit,uint16_t Color_Foreground, uint16_t Color_Background);
    //void Paint_DrawTime(uint16_t Xstart, uint16_t Ystart, PAINT_TIME *pTime, sFONT* Font, uint16_t Color_Foreground, uint16_t Color_Background);

    //pic
    void Paint_DrawBitMap(const unsigned char* image_buffer);
    void Paint_DrawBitMap_Block(const unsigned char* image_buffer, uint8_t Region);

    uint8_t OLED_ModuleInit(void);
    void  OLED_ModuleExit(void);
    void  OLED_GpioModeInput(uint16_t Pin);
    void  OLED_GpioModeOutput(uint16_t Pin);
    void  OLED_Delay_ms(uint32_t xms);
    void  OLED_WriteByte(uint8_t Value);
    void  OLED_WritenByte(uint8_t *pData, uint32_t Len);

    void OLED_Init(void);
    void OLED_Clear(void);
    void OLED_Display(uint8_t *Image);
    void OLED_Write(int iDistance, int iVolume);
    void OLED_WriteGreen(int iDistance, int iVolume);

  protected:
    //static void OLED_Reset(void);
    //static void OLED_WriteReg(uint8_t Reg);
    //static void OLED_WriteData(uint8_t Data);
    //static void OLED_InitReg(void);
    //static void OLED_SetWindow(uint8_t Xstart, uint8_t Ystart, uint8_t Xend, uint8_t Yend);
    void OLED_Reset(void);
    void OLED_WriteReg(uint8_t Reg);
    void OLED_WriteData(uint8_t Data);
    void OLED_InitReg(void);
    void OLED_SetWindow(uint8_t Xstart, uint8_t Ystart, uint8_t Xend, uint8_t Yend);

  private:
    uint8_t *BlackImage;
    uint8_t *GreenImage;
    uint8_t iToggle;
    uint8_t iCenter;

};

#endif
