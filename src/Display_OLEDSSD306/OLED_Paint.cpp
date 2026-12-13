#include <stdint.h>
#include <stdlib.h>
#include <string.h> //memset()
#include <math.h>
#include <iostream>

#include "OLED_Paint.h"
PAINT Paint;
using namespace std;

/// @brief Konstruktor
OledPaint::OledPaint() {
  cout << "OLED test" << endl;

  if(ModuleInit() != 0) {
    cout << "OLED ModuleInit Error" << endl;
    return;
  }

  Reset();             // Hardware reset
  InitReg();           // Set the initialization register
  Delay_ms(200);
  WriteReg(0xAF);      // Turn on the OLED display
}

/// @brief Destruktor
OledPaint::~OledPaint() {
}

/// @brief
/// @param image
/// @param Width
/// @param Height
/// @param Rotate
/// @param Color
void OledPaint::NewImage(uint8_t *image, uint16_t Width, uint16_t Height, uint16_t Rotate, uint16_t Color) {
  Paint.Image = NULL;
  Paint.Image = image;
  Paint.WidthMemory = Width;
  Paint.HeightMemory = Height;
  Paint.Color = Color;
  Paint.Scale = 2;
  Paint.WidthByte = (Width % 8 == 0)? (Width / 8 ): (Width / 8 + 1);
  Paint.HeightByte = Height;
  Paint.Rotate = Rotate;
  Paint.Mirror = MIRROR_NONE;
  if(Rotate == ROTATE_0 || Rotate == ROTATE_180) {
    Paint.Width = Width;
    Paint.Height = Height;
  }
  else {
    Paint.Width = Height;
    Paint.Height = Width;
  }
}

/// @brief
/// @param image
void OledPaint::SelectImage(uint8_t *image) {
  Paint.Image = image;
}

/// @brief
/// @param Rotate
void OledPaint::SetRotate(uint16_t Rotate) {
  std::cout << "SetRotate - not implemented" << std::endl;
}

/// @brief
/// @param scale
void OledPaint::SetScale(uint8_t scale) {
  if(scale == 2){
    Paint.Scale = scale;
    Paint.WidthByte = (Paint.WidthMemory % 8 == 0)? (Paint.WidthMemory / 8 ): (Paint.WidthMemory / 8 + 1);
  }else if(scale == 4){
     Paint.Scale = scale;
      Paint.WidthByte = (Paint.WidthMemory % 4 == 0)? (Paint.WidthMemory / 4 ): (Paint.WidthMemory / 4 + 1);
  }else if(scale ==16) {
      Paint.Scale = scale;
      Paint.WidthByte = (Paint.WidthMemory%2==0) ? (Paint.WidthMemory/2) : (Paint.WidthMemory/2+1);
  }else if(scale ==65) {
      Paint.Scale = scale;
      Paint.WidthByte = Paint.WidthMemory*2;
  }else{
     printf("Set Scale Input parameter error\r\n");
      printf("Scale Only support: 2 4 16 65\r\n");
  }
}

/// @brief
/// @param mirror
void OledPaint::SetMirroring(uint8_t mirror) {
  std::cout << "SetMirroring - not implemented" << std::endl;
}

/// @brief
/// @param Xpoint
/// @param Ypoint
/// @param Color
void OledPaint::SetPixel(uint16_t Xpoint, uint16_t Ypoint, uint16_t Color) {
  if(Xpoint > Paint.Width || Ypoint > Paint.Height){
    std::cout << "Exceeding display boundaries" << std::endl;
    return;
  }
  uint16_t X, Y;
  switch(Paint.Rotate) {
    case 0:
      X = Xpoint;
      Y = Ypoint;
    break;
    case 90:
      X = Paint.WidthMemory - Ypoint - 1;
      Y = Xpoint;
    break;
    case 180:
      X = Paint.WidthMemory - Xpoint - 1;
      Y = Paint.HeightMemory - Ypoint - 1;
    break;
    case 270:
      X = Ypoint;
      Y = Paint.HeightMemory - Xpoint - 1;
    break;
    default:
      return;
  }

  switch(Paint.Mirror) {
    case MIRROR_NONE:
    break;
    case MIRROR_HORIZONTAL:
      X = Paint.WidthMemory - X - 1;
    break;
    case MIRROR_VERTICAL:
      Y = Paint.HeightMemory - Y - 1;
    break;
    case MIRROR_ORIGIN:
      X = Paint.WidthMemory - X - 1;
      Y = Paint.HeightMemory - Y - 1;
    break;
    default:
      return;
  }
  if(X > Paint.WidthMemory || Y > Paint.HeightMemory){
    std::cout << "Exceeding display boundaries" << std::endl;
    return;
  }

  if(Paint.Scale == 2) {
    uint32_t Addr = X / 8 + Y * Paint.WidthByte;
    uint8_t Rdata = Paint.Image[Addr];
    if(Color == BLACK)
      Paint.Image[Addr] = Rdata & ~(0x80 >> (X % 8));
    else
      Paint.Image[Addr] = Rdata | (0x80 >> (X % 8));
  }
  else if(Paint.Scale == 4) {
    uint32_t Addr = X / 4 + Y * Paint.WidthByte;
    Color = Color % 4;//Guaranteed color scale is 4  --- 0~3
    uint8_t Rdata = Paint.Image[Addr];
    Rdata = Rdata & (~(0xC0 >> ((X % 4)*2)));
    Paint.Image[Addr] = Rdata | ((Color << 6) >> ((X % 4)*2));
  }
  else if(Paint.Scale == 16) {
    uint32_t Addr = X / 2 + Y * Paint.WidthByte;
    uint8_t Rdata = Paint.Image[Addr];
    Color = Color % 16;
    Rdata = Rdata & (~(0xf0 >> ((X % 2)*4)));
    Paint.Image[Addr] = Rdata | ((Color << 4) >> ((X % 2)*4));
  }
  else if(Paint.Scale == 65) {
    uint32_t Addr = X*2 + Y*Paint.WidthByte;
    Paint.Image[Addr] = 0xff & (Color>>8);
    Paint.Image[Addr+1] = 0xff & Color;
  }
}


/// @brief Clear the color of the picture
/// @param Color
void OledPaint::Clear(uint16_t Color) {
  if(Paint.Scale == 2 || Paint.Scale == 4) {
    for (uint16_t Y = 0; Y < Paint.HeightByte; Y++) {
      for (uint16_t X = 0; X < Paint.WidthByte; X++ ) {//8 pixel =  1 byte
        uint32_t Addr = X + Y*Paint.WidthByte;
        Paint.Image[Addr] = Color;
      }
    }
  }
  else if(Paint.Scale == 16) {
    for (uint16_t Y = 0; Y < Paint.HeightByte; Y++) {
      for (uint16_t X = 0; X < Paint.WidthByte; X++ ) {//8 pixel =  1 byte
        uint32_t Addr = X + Y*Paint.WidthByte;
        Color = Color & 0x0f;
        Paint.Image[Addr] = (Color<<4) | Color;
      }
    }
  }
  else if(Paint.Scale == 65) {
    for (uint16_t Y = 0; Y < Paint.HeightByte; Y++) {
      for (uint16_t X = 0; X < Paint.WidthByte; X++ ) {//8 pixel =  1 byte
        uint32_t Addr = X*2 + Y*Paint.WidthByte;
        Paint.Image[Addr] = 0x0f & (Color>>8);
        Paint.Image[Addr+1] = 0x0f & Color;
      }
    }
  }
}

/// @brief Clear the color of a window
/// @param Xstart
/// @param Ystart
/// @param Xend
/// @param Yend
/// @param Color
void OledPaint::ClearWindows(uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend, uint16_t Color) {
  uint16_t X, Y;
  for (Y = Ystart; Y < Yend; Y++) {
    for (X = Xstart; X < Xend; X++) {//8 pixel =  1 byte
      OledPaint::SetPixel(X, Y, Color);
    }
  }
}

/// @brief
/// @param Xpoint
/// @param Ypoint
/// @param Color
/// @param Dot_Pixel
/// @param Dot_Style
void OledPaint::DrawPoint(uint16_t Xpoint, uint16_t Ypoint, uint16_t Color,
                     DOT_PIXEL Dot_Pixel, DOT_STYLE Dot_Style)
{
  if (Xpoint > Paint.Width || Ypoint > Paint.Height) {
    //Debug("DrawPoint Input exceeds the normal display range\r\n");
  	printf("Xpoint = %d , Paint.Width = %d  \r\n ",Xpoint,Paint.Width);
	  printf("Ypoint = %d , Paint.Height = %d  \r\n ",Ypoint,Paint.Height);
    return;
  }

  int16_t XDir_Num , YDir_Num;
  if (Dot_Style == DOT_FILL_AROUND) {
    for (XDir_Num = 0; XDir_Num < 2 * Dot_Pixel - 1; XDir_Num++) {
      for (YDir_Num = 0; YDir_Num < 2 * Dot_Pixel - 1; YDir_Num++) {
        if(Xpoint + XDir_Num - Dot_Pixel < 0 || Ypoint + YDir_Num - Dot_Pixel < 0)
          break;
        // printf("x = %d, y = %d\r\n", Xpoint + XDir_Num - Dot_Pixel, Ypoint + YDir_Num - Dot_Pixel);
        SetPixel(Xpoint + XDir_Num - Dot_Pixel, Ypoint + YDir_Num - Dot_Pixel, Color);
      }
    }
  }
  else {
    for (XDir_Num = 0; XDir_Num <  Dot_Pixel; XDir_Num++) {
      for (YDir_Num = 0; YDir_Num <  Dot_Pixel; YDir_Num++) {
        SetPixel(Xpoint + XDir_Num - 1, Ypoint + YDir_Num - 1, Color);
      }
    }
  }
}


/// @brief Draw a line of arbitrary slope
/// @param Xstart
/// @param Ystart
/// @param Xend
/// @param Yend
/// @param Color
/// @param Line_width
/// @param Line_Style
void OledPaint::DrawLine(uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend,
                    uint16_t Color, DOT_PIXEL Line_width, LINE_STYLE Line_Style) {
  if (Xstart > Paint.Width || Ystart > Paint.Height || Xend > Paint.Width || Yend > Paint.Height) {
    printf("OledPaint::DrawLine Input exceeds the normal display range\r\n");
    return;
  }

  uint16_t Xpoint = Xstart;
  uint16_t Ypoint = Ystart;
  int dx = (int)Xend - (int)Xstart >= 0 ? Xend - Xstart : Xstart - Xend;
  int dy = (int)Yend - (int)Ystart <= 0 ? Yend - Ystart : Ystart - Yend;

  // Increment direction, 1 is positive, -1 is counter;
  int XAddway = Xstart < Xend ? 1 : -1;
  int YAddway = Ystart < Yend ? 1 : -1;

  //Cumulative error
  int Esp = dx + dy;
  char Dotted_Len = 0;

  for (;;) {
    Dotted_Len++;
    //Painted dotted line, 2 point is really virtual
    if (Line_Style == LINE_STYLE_DOTTED && Dotted_Len % 3 == 0) {
      if(Color)
        OledPaint::DrawPoint(Xpoint, Ypoint, BLACK, Line_width, DOT_STYLE_DFT);
       else
         OledPaint::DrawPoint(Xpoint, Ypoint, WHITE, Line_width, DOT_STYLE_DFT);
       Dotted_Len = 0;
    }
    else {
      OledPaint::DrawPoint(Xpoint, Ypoint, Color, Line_width, DOT_STYLE_DFT);
    }
    if (2 * Esp >= dy) {
      if (Xpoint == Xend)
        break;
      Esp += dy;
      Xpoint += XAddway;
    }
    if (2 * Esp <= dx) {
      if (Ypoint == Yend)
         break;
      Esp += dx;
      Ypoint += YAddway;
    }
  }
}

/// @brief Draw a rectangle
/// @param Xstart
/// @param Ystart
/// @param Xend
/// @param Yend
/// @param Color
/// @param Line_width
/// @param Draw_Fill
void OledPaint::DrawRectangle(uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend,
                         uint16_t Color, DOT_PIXEL Line_width, DRAW_FILL Draw_Fill) {
  if (Xstart > Paint.Width || Ystart > Paint.Height ||
      Xend > Paint.Width || Yend > Paint.Height) {
      printf("Input exceeds the normal display range\r\n");
      return;
  }

  if (Draw_Fill) {
     uint16_t Ypoint;
     for(Ypoint = Ystart; Ypoint < Yend; Ypoint++) {
       OledPaint::DrawLine(Xstart, Ypoint, Xend, Ypoint, Color , Line_width, LINE_STYLE_SOLID);
     }
  } else {
    OledPaint::DrawLine(Xstart, Ystart, Xend, Ystart, Color, Line_width, LINE_STYLE_SOLID);
    OledPaint::DrawLine(Xstart, Ystart, Xstart, Yend, Color, Line_width, LINE_STYLE_SOLID);
    OledPaint::DrawLine(Xend, Yend, Xend, Ystart, Color, Line_width, LINE_STYLE_SOLID);
    OledPaint::DrawLine(Xend, Yend, Xstart, Yend, Color, Line_width, LINE_STYLE_SOLID);
  }
}

/// @brief
/// @param X_Center
/// @param Y_Center
/// @param Radius
/// @param Color
/// @param Line_width
/// @param Draw_Fill
void OledPaint::DrawCircle(uint16_t X_Center, uint16_t Y_Center, uint16_t Radius,
                      uint16_t Color, DOT_PIXEL Line_width, DRAW_FILL Draw_Fill)
{
    if (X_Center > Paint.Width || Y_Center >= Paint.Height) {
        printf("OledPaint::DrawCircle Input exceeds the normal display range\r\n");
        return;
    }

    //Draw a circle from(0, R) as a starting point
    int16_t XCurrent, YCurrent;
    XCurrent = 0;
    YCurrent = Radius;

    //Cumulative error,judge the next point of the logo
    int16_t Esp = 3 - (Radius << 1 );

    int16_t sCountY;
    if (Draw_Fill == DRAW_FILL_FULL) {
        while (XCurrent <= YCurrent ) { //Realistic circles
            for (sCountY = XCurrent; sCountY <= YCurrent; sCountY ++ ) {
                OledPaint::DrawPoint(X_Center + XCurrent, Y_Center + sCountY, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);//1
                OledPaint::DrawPoint(X_Center - XCurrent, Y_Center + sCountY, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);//2
                OledPaint::DrawPoint(X_Center - sCountY, Y_Center + XCurrent, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);//3
                OledPaint::DrawPoint(X_Center - sCountY, Y_Center - XCurrent, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);//4
                OledPaint::DrawPoint(X_Center - XCurrent, Y_Center - sCountY, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);//5
                OledPaint::DrawPoint(X_Center + XCurrent, Y_Center - sCountY, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);//6
                OledPaint::DrawPoint(X_Center + sCountY, Y_Center - XCurrent, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);//7
                OledPaint::DrawPoint(X_Center + sCountY, Y_Center + XCurrent, Color, DOT_PIXEL_DFT, DOT_STYLE_DFT);
            }
            if (Esp < 0 )
                Esp += 4 * XCurrent + 6;
            else {
                Esp += 10 + 4 * (XCurrent - YCurrent );
                YCurrent --;
            }
            XCurrent ++;
        }
    } else { //Draw a hollow circle
        while (XCurrent <= YCurrent ) {
            OledPaint::DrawPoint(X_Center + XCurrent, Y_Center + YCurrent, Color, Line_width, DOT_STYLE_DFT);//1
            OledPaint::DrawPoint(X_Center - XCurrent, Y_Center + YCurrent, Color, Line_width, DOT_STYLE_DFT);//2
            OledPaint::DrawPoint(X_Center - YCurrent, Y_Center + XCurrent, Color, Line_width, DOT_STYLE_DFT);//3
            OledPaint::DrawPoint(X_Center - YCurrent, Y_Center - XCurrent, Color, Line_width, DOT_STYLE_DFT);//4
            OledPaint::DrawPoint(X_Center - XCurrent, Y_Center - YCurrent, Color, Line_width, DOT_STYLE_DFT);//5
            OledPaint::DrawPoint(X_Center + XCurrent, Y_Center - YCurrent, Color, Line_width, DOT_STYLE_DFT);//6
            OledPaint::DrawPoint(X_Center + YCurrent, Y_Center - XCurrent, Color, Line_width, DOT_STYLE_DFT);//7
            OledPaint::DrawPoint(X_Center + YCurrent, Y_Center + XCurrent, Color, Line_width, DOT_STYLE_DFT);//0

            if (Esp < 0 )
                Esp += 4 * XCurrent + 6;
            else {
                Esp += 10 + 4 * (XCurrent - YCurrent );
                YCurrent --;
            }
            XCurrent ++;
        }
    }
}

/// @brief
/// @param Xpoint
/// @param Ypoint
/// @param Acsii_Char
/// @param Font
/// @param Color_Foreground
/// @param Color_Background
void OledPaint::DrawChar(uint16_t Xpoint, uint16_t Ypoint, const char Acsii_Char,
                    sFONT* Font, uint16_t Color_Foreground, uint16_t Color_Background)
{
    uint16_t Page, Column;

    if (Xpoint > Paint.Width || Ypoint > Paint.Height) {
        printf("OledPaint::DrawChar Input exceeds the normal display range\r\n");
        return;
    }

    uint32_t Char_Offset = (Acsii_Char - ' ') * Font->Height * (Font->Width / 8 + (Font->Width % 8 ? 1 : 0));
    const unsigned char *ptr = &Font->table[Char_Offset];

    for (Page = 0; Page < Font->Height; Page ++ ) {
        for (Column = 0; Column < Font->Width; Column ++ ) {

            //To determine whether the font background color and screen background color is consistent
            if (FONT_BACKGROUND == Color_Background) { //this process is to speed up the scan
                if (*ptr & (0x80 >> (Column % 8)))
                    OledPaint::SetPixel(Xpoint + Column, Ypoint + Page, Color_Foreground);
                    // OledPaint::DrawPoint(Xpoint + Column, Ypoint + Page, Color_Foreground, DOT_PIXEL_DFT, DOT_STYLE_DFT);
            } else {
                if (*ptr & (0x80 >> (Column % 8))) {
                    OledPaint::SetPixel(Xpoint + Column, Ypoint + Page, Color_Foreground);
                    // OledPaint::DrawPoint(Xpoint + Column, Ypoint + Page, Color_Foreground, DOT_PIXEL_DFT, DOT_STYLE_DFT);
                } else {
                    OledPaint::SetPixel(Xpoint + Column, Ypoint + Page, Color_Background);
                    // OledPaint::DrawPoint(Xpoint + Column, Ypoint + Page, Color_Background, DOT_PIXEL_DFT, DOT_STYLE_DFT);
                }
            }
            //One pixel is 8 bits
            if (Column % 8 == 7)
                ptr++;
        }// Write a line
        if (Font->Width % 8 != 0)
            ptr++;
    }// Write all
}

/// @brief
/// @param Xstart
/// @param Ystart
/// @param pString
/// @param Font
/// @param Color_Foreground
/// @param Color_Background
void OledPaint::DrawString(uint16_t Xstart, uint16_t Ystart, const char * pString,
                         sFONT* Font, uint16_t Color_Foreground, uint16_t Color_Background)
{
    uint16_t Xpoint = Xstart;
    uint16_t Ypoint = Ystart;

    if (Xstart > Paint.Width || Ystart > Paint.Height) {
        printf("OledPaint::DrawString_EN Input exceeds the normal display range\r\n");
        return;
    }

    while (* pString != '\0') {
        //if X direction filled , reposition to(Xstart,Ypoint),Ypoint is Y direction plus the Height of the character
        if ((Xpoint + Font->Width ) > Paint.Width ) {
            Xpoint = Xstart;
            Ypoint += Font->Height;
        }

        // If the Y direction is full, reposition to(Xstart, Ystart)
        if ((Ypoint  + Font->Height ) > Paint.Height ) {
            Xpoint = Xstart;
            Ypoint = Ystart;
        }
        OledPaint::DrawChar(Xpoint, Ypoint, * pString, Font, Color_Background, Color_Foreground);

        //The next character of the address
        pString ++;

        //The next word of the abscissa increases the font of the broadband
        Xpoint += Font->Width;
    }
}

#define  ARRAY_LEN 255
/// @brief
/// @param Xpoint
/// @param Ypoint
/// @param Nummber
/// @param Font
/// @param Digit
/// @param Color_Foreground
/// @param Color_Background
void OledPaint::DrawNum(uint16_t Xpoint, uint16_t Ypoint, double Nummber,
                   sFONT* Font, uint16_t Digit,uint16_t Color_Foreground, uint16_t Color_Background)
{
    int16_t Num_Bit = 0, Str_Bit = 0;
    uint8_t Str_Array[ARRAY_LEN] = {0}, Num_Array[ARRAY_LEN] = {0};
    uint8_t *pStr = Str_Array;
    int temp = Nummber;
    float decimals;
    uint8_t i;
    if (Xpoint > Paint.Width || Ypoint > Paint.Height) {
        printf("OledPaint::DisNum Input exceeds the normal display range\r\n");
        return;
    }

    if(Digit > 0) {
        decimals = Nummber - temp;
        for(i=Digit; i > 0; i--) {
            decimals*=10;
        }
        temp = decimals;
        //Converts a number to a string
        for(i=Digit; i>0; i--) {
            Num_Array[Num_Bit] = temp % 10 + '0';
            Num_Bit++;
            temp /= 10;
        }
        Num_Array[Num_Bit] = '.';
        Num_Bit++;
    }

    temp = Nummber;
    //Converts a number to a string
    while (temp) {
        Num_Array[Num_Bit] = temp % 10 + '0';
        Num_Bit++;
        temp /= 10;
    }

    //The string is inverted
    while (Num_Bit > 0) {
        Str_Array[Str_Bit] = Num_Array[Num_Bit - 1];
        Str_Bit ++;
        Num_Bit --;
    }

    //show
    DrawString(Xpoint, Ypoint, (const char*)pStr, Font, Color_Background, Color_Foreground);

    //DrawString_EN(0, 30, "Distance: ", Font, Color_Background, Color_Foreground);

}

/// @brief
/// @param image_buffer
void OledPaint::DrawBitMap(const unsigned char* image_buffer) {
  uint16_t x, y;
  uint32_t Addr = 0;

  for (y = 0; y < Paint.HeightByte; y++) {
    for (x = 0; x < Paint.WidthByte; x++) {//8 pixel =  1 byte
      Addr = x + y * Paint.WidthByte;
      Paint.Image[Addr] = (unsigned char)image_buffer[Addr];
    }
  }
}

/// @brief
/// @param image_buffer
/// @param Region
void OledPaint::DrawBitMap_Block(const unsigned char* image_buffer, uint8_t Region) {
  uint16_t x, y;
  uint32_t Addr = 0;
  for (y = 0; y < Paint.HeightByte; y++) {
    for (x = 0; x < Paint.WidthByte; x++) {//8 pixel =  1 byte
      Addr = x + y * Paint.WidthByte ;
      Paint.Image[Addr] = \
             (unsigned char)image_buffer[Addr+ (Paint.HeightByte)*Paint.WidthByte*(Region - 1)];
    }
  }
}

// ############################################################################################


void OledPaint::Reset(void) {
  digitalWrite(OLED_RST, 1);  // RST_1;
  Delay_ms(100);
  digitalWrite(OLED_RST, 0);  // RST_0;
  Delay_ms(100);
  digitalWrite(OLED_RST, 1);  // RST_1;
  Delay_ms(100);
}

void OledPaint::WriteReg(uint8_t Reg) {
  digitalWrite(OLED_DC, 0);   // DC_0;
  WriteByte(Reg);
}

void OledPaint::WriteData(uint8_t Data) {
  digitalWrite(OLED_DC, 1);   // DC_1;
  WriteByte(Data);
}

void OledPaint::InitReg(void) {
  WriteReg(0xae);//--turn off oled panel

  WriteReg(0x15);    //   set column address
  WriteReg(0x00);    //  start column   0
  WriteReg(0x7f);    //  end column   127

  WriteReg(0x75);    //   set row address
  WriteReg(0x00);    //  start row   0
  WriteReg(0x7f);    //  end row   127

  WriteReg(0x81);  // set contrast control
  WriteReg(0x80);

  WriteReg(0xa0);    // gment remap
  WriteReg(0x51);   //51

  WriteReg(0xa1);  // start line
  WriteReg(0x00);

  WriteReg(0xa2);  // display offset
  WriteReg(0x00);

  WriteReg(0xa4);    // rmal display
  WriteReg(0xa8);    // set multiplex ratio
  WriteReg(0x7f);

  WriteReg(0xb1);  // set phase leghth
  WriteReg(0xf1);

  WriteReg(0xb3);  // set dclk
  WriteReg(0x00);  //80Hz:0xc1 90Hz:0xe1   100Hz:0x00   110Hz:0x30 120Hz:0x50   130Hz:0x70     01

  WriteReg(0xab);  //
  WriteReg(0x01);  //

  WriteReg(0xb6);  // set phase leghth
  WriteReg(0x0f);

  WriteReg(0xbe);
  WriteReg(0x0f);

  WriteReg(0xbc);
  WriteReg(0x08);

  WriteReg(0xd5);
  WriteReg(0x62);

  WriteReg(0xfd);
  WriteReg(0x12);
}

void OledPaint::Init(void) {
  Reset();             // Hardware reset
  InitReg();           // Set the initialization register
  Delay_ms(200);
  WriteReg(0xAF);      // Turn on the OLED display
}

void OledPaint::SetWindow(uint8_t Xstart, uint8_t Ystart, uint8_t Xend, uint8_t Yend) {
  if((Xstart > OLED_1in5_WIDTH) || (Ystart > OLED_1in5_HEIGHT) ||
     (Xend > OLED_1in5_WIDTH) || (Yend > OLED_1in5_HEIGHT))
      return;
  WriteReg(0x15);
  WriteReg(Xstart/2);
  WriteReg(Xend/2 - 1);

  WriteReg(0x75);
  WriteReg(Ystart);
  WriteReg(Yend - 1);
}

void OledPaint::Clear(void) {
  uint16_t i;
  SetWindow(0, 0, 128, 128);
  for(i=0; i<OLED_1in5_WIDTH*OLED_1in5_HEIGHT/2; i++){
    WriteData(0x00);
  }
}

void OledPaint::Display(uint8_t *Image) {
  uint16_t i, j, temp;
  SetWindow(0, 0, 128, 128);
  for(i=0; i<OLED_1in5_HEIGHT; i++) {
    for(j=0; j<OLED_1in5_WIDTH/2; j++) {
      temp = Image[j + i*64];
      WriteData(temp);
    }
  }
}


// ############################################################################################
// ############### Basis
// ############################################################################################

/// @brief
/// @param Pin
void OledPaint::GpioModeInput(uint16_t Pin) {
  pinMode(Pin, INPUT);
}
/// @brief
/// @param Pin
void OledPaint::GpioModeOutput(uint16_t Pin) {
  pinMode(Pin, OUTPUT);
}

/// @brief
/// @param xms
void OledPaint::Delay_ms(uint32_t xms) {
  delay(xms);
}

/// @brief
/// @param
/// @return
uint8_t OledPaint::ModuleInit(void) {
  GpioModeOutput(OLED_CS);
  GpioModeOutput(OLED_RST);
  GpioModeOutput(OLED_DC);

  #if USE_SPI
    printf("USE_SPI\r\n");
    //wiringPiSPISetup(0,9000000);
    wiringPiSPISetupMode(0, 9000000, 3);
  #endif
  return 0;
}

/// @brief
/// @param Value
void OledPaint::WriteByte(uint8_t Value) {
  wiringPiSPIDataRW(0,&Value,1);
}

/// @brief
/// @param pData
/// @param Len
void OledPaint::WritenByte(uint8_t *pData, uint32_t Len) {
  wiringPiSPIDataRW(0, pData, Len);
}

/// @brief
/// @param
void OledPaint::ModuleExit(void) {
  digitalWrite(OLED_CS, 0);
  digitalWrite(OLED_RST, 1);
  digitalWrite(OLED_DC, 0);
}
