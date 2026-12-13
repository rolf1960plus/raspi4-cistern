
//#define _AMPEL
//#define _7SEG
#define _USCHALL


#ifdef _USCHALL
#include <wiringPi.h>
#include <wiringSerial.h>
#include <string>
#include <signal.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>
#include <exception> // Für generelles Exception-Handling
#include <stdexcept> // Für spezifische Standardausnahmen (optional)

#include "libHCSR04.h"
#include "LedTrafficLight.h"

#include "OLED_Paint.h"



using namespace std;
// AMPEL
#define LEDRED      23   // GPIO.23
#define LEDYELLOW   24   // GPIO.24
#define LEDGREEN    25   // GPIO.25
// 7SEG
#define CLKPIN       4    // GPIO.4
#define DIOPIN       5    // GPIO.5
#define BRIGHTNESS  30    // Brightness in %

// Taster/Schalter
#define SW1_BUTTON  21   // GPIO.21
#define SW1_SWITCH  22   // GPIO.22
// Relais
#define REL_LEFT    28   // GPIO.28
#define REL_RIGHT   29   // GPIO.29


int iDistance = 0;   // gemessene Distanz in cm.
int iIdx;
char acDistance[4];
int m_iDistanceTS = 0;

//################################################################
int main() {
  cout << "Start" << endl;

  // wiringPiSetup(): Verwendet die interne wiringPi-Pin-Nummerierung.
  // wiringPiSetupGpio(): Verwendet die GPIO-Pin-Nummerierung direkt vom Raspberry Pi Board.
  if (wiringPiSetup() == -1)
    return -1;
  cout << "Start Main" << endl;

  // OLED - SPI
  //signal(SIGINT, Handler);
  //oled_test();

	cout << "OLED Test"  << endl;
  OledPaint oTdisp;

  oTdisp.OLED_Write(iDistance, 0);

  // ABSTAND
  HCSR04 ultrasonic;

  // AMPEL
  LedTrafficLight trafficlight(LEDGREEN, LEDRED, LEDYELLOW);
  trafficlight.Init();

  int iDistance2cnd = 0;
  int iTest = 7;
  int iCounter  = 0;
  // Erstellen und Starten des zweiten Threads
  //std::thread dist_thread(checkDistance);
  //std::thread test_thread(testThread, iTest);

  // Taster/Schalter
  //#define SW1_BUTTON  21   // GPIO.21
  //#define SW1_SWITCH  22   // GPIO.22
  pinMode(SW1_BUTTON, INPUT);
  pinMode(SW1_SWITCH, INPUT);
  int iButton = digitalRead(SW1_BUTTON);
  int iSwitch = digitalRead(SW1_SWITCH);
  int iButtonToggle = 0;

  // Relais
  //#define REL_LEFT   21   // GPIO.28
  //#define REL_RIGHT  22   // GPIO.29
  pinMode(REL_LEFT, OUTPUT);
  pinMode(REL_RIGHT, OUTPUT);


  while(1) {
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 500ms Pause
    //iDistance2cnd = m_iDistanceTS;
    iDistance2cnd = ultrasonic.GetDistanceInm();

    iButton = digitalRead(SW1_BUTTON);
    iSwitch = digitalRead(SW1_SWITCH);

    if(iButton) {
      //digitalWrite(REL_LEFT,1);
    }
    else {
      if (iButtonToggle)
        iButtonToggle = 0;
      else
        iButtonToggle = 1;
      //digitalWrite(REL_LEFT,0);
    }

    cout << "Toggle:  " << iButtonToggle << endl;

    if(iSwitch)
      digitalWrite(REL_RIGHT,1);
    else
      digitalWrite(REL_RIGHT,0);


    cout << "Distance is " << iDistance2cnd << " cm." << "Count: " << iCounter++ << endl;

    if (iDistance2cnd < 50 )
      trafficlight.Green();
    else if (iDistance2cnd < 70)
      trafficlight.Yellow();
    else
      trafficlight.Red();

    int iDurchmesser = 230;
    int iRadius = iDurchmesser/2;
    int iHoehe = 250;

    if (iDistance2cnd > iHoehe)
      iDistance2cnd = iHoehe;

    int iVolume = 3.14 * (iRadius * iRadius) * (iHoehe - iDistance2cnd);  // ccm
    iVolume = iVolume/1000;                                           // Liter

    //oTdisp.OLED_Write(iDistance2cnd);
    if (iButtonToggle)
      oTdisp.OLED_WriteGreen(iDistance2cnd, iVolume);
    else
      oTdisp.OLED_Write(iDistance2cnd, iVolume);

  }
  return(0);
}
#endif
