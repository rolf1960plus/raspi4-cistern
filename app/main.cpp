
#include <wiringPi.h>
#include <wiringSerial.h>
#include <wiringPiSPI.h>
#include <string>
#include <signal.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <exception> // Für generelles Exception-Handling
#include <stdexcept> // Für spezifische Standardausnahmen (optional)

#include "libHCSR04.h"
#include "TM1637Display.h"
#include "LedTrafficLight.h"

#include "serialIfc.h"
//#include "GUI_Paint.h"

#include "DEV_Config.h"
#include "OLED_Test.h"

//extern "C" {
  #include "GUI_BMPfile.h"
  #include "OLED_1in5.h"
  //#include "OLED_1in5_b.h"
  //#include "OLED_1in5_rgb.h"
  #include "GUI_Paint.h"
//}


using namespace std;
// AMPEL
#define LEDRED      23   // GPIO.23
#define LEDYELLOW   24   // GPIO.24
#define LEDGREEN    25   // GPIO.25
// ULTRASCHALL
#define TRIGGER     27    // GPIO.27
#define ECHO         0    // GPIO.0
// 7SEG
#define CLKPIN       4    // GPIO.4
#define DIOPIN       5    // GPIO.5
#define BRIGHTNESS  30    // Brightness in %

int iDistance = 0;   // gemessene Distanz in cm.
int iIdx;
char acDistance[4];
int m_iDistanceTS = 0;

#define OLED_CS         10
#define OLED_RST        2
#define OLED_DC         6
#define OLED_WIDTH      128  //OLED width
#define OLED_HEIGHT     128  //OLED height


void SPI_WriteReg(uint8_t Value) {
  digitalWrite(OLED_DC, 0);  //OLED_DC_0;
  wiringPiSPIDataRW(0,&Value,1);
}
void SPI_WriteData(uint8_t Value) {
  digitalWrite(OLED_DC, 1);  //OLED_DC_1;
  wiringPiSPIDataRW(0,&Value,1);
}

void SPI_Write_nByte(uint8_t *pData, uint32_t Len) {
  wiringPiSPIDataRW(0, pData, Len);
}

void SetWindow(void) {
  // X
  SPI_WriteReg(0x15);
  SPI_WriteReg(0);
  SPI_WriteReg(128/2 - 1);
  // y
  SPI_WriteReg(0x75);
  SPI_WriteReg(0);
  SPI_WriteReg(128 - 1);
}

// OLED Nachbau
void oledTest(int iInit) {
  cout << "OLED Init 128 x 128" << endl;
	// DEV_GPIO_Init();
  pinMode(OLED_CS, OUTPUT);    // DEV_GPIO_Mode(OLED_CS, 1);
  pinMode(OLED_RST, OUTPUT);   // DEV_GPIO_Mode(OLED_RST, 1);
  pinMode(OLED_DC, OUTPUT);    // DEV_GPIO_Mode(OLED_DC, 1);

  cout << "OLED Init SPI" << endl;
  wiringPiSPISetupMode(0, 9000000, 3);   // SPI

  //Hardware reset : OLED_Reset();
  cout << "OLED Reset Hardware" << endl;
  digitalWrite(OLED_RST, 1);  //OLED_RST_1;
  delay(100);
  digitalWrite(OLED_RST, 0);  //OLED_RST_0;
  delay(100);
  digitalWrite(OLED_RST, 1);  //OLED_RST_1;
  delay(100);

  //Set the initialization register    OLED_InitReg();
  cout << "OLED Init Register" << endl;
  SPI_WriteReg(0xae);//--turn off oled panel
  SPI_WriteReg(0x15);    //   set column address
  SPI_WriteReg(0x00);    //  start column   0
  SPI_WriteReg(0x7f);    //  end column   127
  SPI_WriteReg(0x75);    //   set row address
  SPI_WriteReg(0x00);    //  start row   0
  SPI_WriteReg(0x7f);    //  end row   127
  SPI_WriteReg(0x81);    // set contrast control
  SPI_WriteReg(0x80);
  SPI_WriteReg(0xa0);    // gment remap
  SPI_WriteReg(0x51);    //51
  SPI_WriteReg(0xa1);    // start line
  SPI_WriteReg(0x00);
  SPI_WriteReg(0xa2);    // display offset
  SPI_WriteReg(0x00);
  SPI_WriteReg(0xa4);    // rmal display
  SPI_WriteReg(0xa8);    // set multiplex ratio
  SPI_WriteReg(0x7f);
  SPI_WriteReg(0xb1);    // set phase leghth
  SPI_WriteReg(0xf1);
  SPI_WriteReg(0xb3);    // set dclk
  SPI_WriteReg(0x00);    //80Hz:0xc1 90Hz:0xe1   100Hz:0x00   110Hz:0x30 120Hz:0x50   130Hz:0x70     01
  SPI_WriteReg(0xab);    //
  SPI_WriteReg(0x01);    //
  SPI_WriteReg(0xb6);    // set phase leghth
  SPI_WriteReg(0x0f);
  SPI_WriteReg(0xbe);
  SPI_WriteReg(0x0f);
  SPI_WriteReg(0xbc);
  SPI_WriteReg(0x08);
  SPI_WriteReg(0xd5);
  SPI_WriteReg(0x62);
  SPI_WriteReg(0xfd);
  SPI_WriteReg(0x12);
  delay(200);

  //Turn on the OLED display  OLED_WriteReg(0xAF);
  cout << "OLED Turn On" << endl;
  SPI_WriteReg(0xAF);

  // Set the display Window(Xstart, Ystart, Xend, Yend)
  SetWindow();

  for (int y = 0; y < 10 ; y++) {
    for(int i = 0; i < (OLED_WIDTH * OLED_HEIGHT)/2; i++) {
      SPI_WriteData(0x00);
    }
    delay(1000);
    for(int i=0; i < (OLED_WIDTH * OLED_HEIGHT)/2; i++) {
      delay(50);
      SPI_WriteData(0xFF);
    }
    delay(1000);
    for(int i=0; i < (OLED_WIDTH * OLED_HEIGHT)/2; i++) {
      SPI_WriteData(0x02);
    }
    delay(1000);
  }
}

// Beispiel-Funktion, die im zweiten Thread ausgeführt wird
void checkDistance() {

  // ABSTAND
  HCSR04 ultrasonic;
  ultrasonic.init(TRIGGER, ECHO);

  while (1) {
    iDistance = (int)ultrasonic.distance(1000000);
    //display.Show(iDistance);
    cout << "Distance is " << iDistance << " cm." << endl;

    std::this_thread::sleep_for(std::chrono::seconds(1)); // 1 Sekunde warten

  }
}


//################################################################
int main() {
  cout << "Start" << endl;

  // wiringPiSetup(): Verwendet die interne wiringPi-Pin-Nummerierung.
  // wiringPiSetupGpio(): Verwendet die GPIO-Pin-Nummerierung direkt vom Raspberry Pi Board.
  if (wiringPiSetup() == -1)
    return -1;
  cout << "Start Main" << endl;

	cout << "OLED Test"  << endl;

  // ABSTAND
  HCSR04 ultrasonic;
  ultrasonic.init(TRIGGER, ECHO);

  // AMPEL
  LedTrafficLight trafficlight(LEDGREEN, LEDRED, LEDYELLOW);
  trafficlight.Init();

  // OLED
  oledTest(0);


  int iDistance2cnd = 0;
  int iTest = 7;
  int iUartNo;


  std::thread dist_thread(checkDistance);

  while(1) {

    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 500ms Pause

    //iDistance2cnd = m_iDistanceTS;
    iDistance2cnd = iDistance;

    if (iDistance2cnd < 50 )
      trafficlight.Green();
    else if (iDistance2cnd < 70)
      trafficlight.Yellow();
    else
      trafficlight.Red();

  }

  //ultrasonic.test();

  return(0);
}
