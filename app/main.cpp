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

#include "CcUltrasonic.h"
#include "CcTrafficLight.h"
#include "CcHandleFile.h"
#include "CcLedAndBtns.h"
#include "CcADS1115_pi.h"

#include "OLED_Paint.h"
#include "OLED_Show.h"

using namespace std;

//#define CONTENT_TEST

// Relais
#define REL_LEFT    28   // GPIO.28
#define REL_RIGHT   29   // GPIO.29

uint16_t iCounter = 0;   // TestCounter
uint16_t iScreen = 0;    // aktueller Screen: 0 - 1 - 2
uint16_t iRelaisToggle = 0;      // Relais
uint16_t iFillingBlocked = 0;    // Nachfüllen blockiert

uint16_t iDistanceInCm = 0;
uint16_t iRawDistanceInCm = 0;
uint16_t iContentInLit = 1000;   // 1000 Liter

uint16_t iPressure_ContentInLit = 1000;   // 1000 Liter

bool bSwitch = false;
bool bSwitchTmp = false;
bool bButton = false;
bool bButtonTmp = false;

bool bForceFilling = true;

#ifdef CONTENT_TEST

uint16_t iTestContentInLit = 1000;   // 1000 Liter
bool bUp = true;  //füllen

bool ContentTest(void) {
  if(bUp) {
    iTestContentInLit += 100;
    if(iTestContentInLit > 5000)
      bUp = false;
  }
  else {
    if(iTestContentInLit > 100)
      iTestContentInLit -= 100;
    else
      bUp = true;
  }
  return true;
}

#endif

bool InitScreen(void) {
  return true;
}


//################################################################
int main() {
  cout << "Start" << endl;

  // wiringPiSetup(): Verwendet die interne wiringPi-Pin-Nummerierung.
  // wiringPiSetupGpio(): Verwendet die GPIO-Pin-Nummerierung direkt vom Raspberry Pi Board.
  if (wiringPiSetup() == -1)
    return -1;
  cout << "Start Main" << endl;
  OledShow     oView;          // OLED 128 x 128
  CledAndBtn   oLaB;           // Switch - Btn - LED
  Ultrasonic   ultrasonic;     // ABSTAND
  TrafficLight trafficlight;   // AMPEL
  ADS1115pi    pressure;       // Drucksensor

  // Relais
  pinMode(REL_LEFT, OUTPUT);
  pinMode(REL_RIGHT, OUTPUT);
  digitalWrite(REL_LEFT,1);
  digitalWrite(REL_RIGHT,1);

  // Show

  /// Vorbelegung
  // MAIN - MAIN - MAIN
  #define Cist_X1  44
  #define Cist_Y1  30
  #define Cist_X2 118
  #define Cist_Y2 110
  //  --- x -
  // |
  // |   30   44                 118
  // |         |                  |
  // |         |                  |
  // |         |                  |
  // |         |                  |
  // y         |                  |
  // |         |                  |
  // |         |                  |
  // |         |                  |
  // |   110    ------------------

  //                                      x1 /  y1/ x2/  y2/
  oView.DrawLine(OledShow::eMainScreen, Cist_X1, Cist_Y1, Cist_X1, Cist_Y2);
  oView.DrawLine(OledShow::eMainScreen, Cist_X2, Cist_Y1, Cist_X2, Cist_Y2);
  oView.DrawLine(OledShow::eMainScreen, Cist_X1, Cist_Y2, Cist_X2, Cist_Y2);

  //oView.DrawRectangle(OledShow::eMainScreen, (Cist_X1+4), ((Cist_Y2-4) + iContentInLit/76), (Cist_X2-4), (Cist_Y2-4));

  oView.Write12(OledShow::eMainScreen, 4, (Cist_Y1), "5000");
  oView.Write12(OledShow::eMainScreen, 4, Cist_Y1 + ((Cist_Y2 - Cist_Y1)/2), "2500");
  oView.Write12(OledShow::eMainScreen, 4, Cist_Y2, "0000");

  //                                      x1 /  y1/ x2/  y2/
  oView.DrawLine(OledShow::eMainScreen2nd, Cist_X1, Cist_Y1, Cist_X1, Cist_Y2);
  oView.DrawLine(OledShow::eMainScreen2nd, Cist_X2, Cist_Y1, Cist_X2, Cist_Y2);
  oView.DrawLine(OledShow::eMainScreen2nd, Cist_X1, Cist_Y2, Cist_X2, Cist_Y2);

  //oView.DrawRectangle(OledShow::eMainScreen, (Cist_X1+4), ((Cist_Y2-4) + iContentInLit/76), (Cist_X2-4), (Cist_Y2-4));

  oView.Write12(OledShow::eMainScreen2nd, 4, (Cist_Y1), "5000");
  oView.Write12(OledShow::eMainScreen2nd, 4, Cist_Y1 + ((Cist_Y2 - Cist_Y1)/2), "2500");
  oView.Write12(OledShow::eMainScreen2nd, 4, Cist_Y2, "0000");

  // STATUS - STATUS - STATUS
  oView.Write(OledShow::eStatusScreen, 4, 10, "Distance");
  oView.Write(OledShow::eStatusScreen, 4, 50, "RawDistance");
  oView.Write(OledShow::eStatusScreen, 4, 90, "Contents");

  // INFO - INFO - INFO
  //oView.DrawCircle(OledShow::eInfoScreen, 60, 60, 20);
  oView.Write(OledShow::eInfoScreen, 4, 10, "Cistern");

  if (!pressure.begin()) {
    std::cerr << "ADS1115 nicht gefunden\n";
  //  return 1;
  }

  uint16_t iTmpContent = 0;
  uint16_t iPresssure_TmpContent = 0;
  uint16_t iYVar = 0;

  uint16_t iTmpLeftBtn     = oLaB.GetLeftButton();
  uint16_t iTmpLeftSwitch  = oLaB.GetLeftSwitch();
  uint16_t iTmpRightBtn    = oLaB.GetRightButton();
  uint16_t iTmpRightSwitch = oLaB.GetRightSwitch();

  bool bRelSate = false;

  while(1) {
    //std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 500ms Pause

    //double raw = pressure.readRaw(0);
    //std::cout << "RAW = " << raw << " Dig\n";

    //double v = pressure.readVoltage(0);
    //std::cout << "U = " << v << " V\n";
    //usleep(500000);


   // cout << "Distance is " << iDistanceInCm << " cm." << "Count: " << iCounter++ << endl;

    trafficlight.SwitchTrafficLight(iPressure_ContentInLit, false);   // Drucksensor
//    trafficlight.SwitchTrafficLight(iContentInLit, false);

    // Mainscreen DRUCKSENSOR
    // Füllstand lesen
    iPressure_ContentInLit = pressure.GetContentInLit();

    if(iPressure_ContentInLit != iPresssure_TmpContent) {
        // [1] - alten Bereich löschen
      iYVar =  (Cist_Y2-4) - iPresssure_TmpContent/76;
      oView.ClearRectangle(OledShow::eMainScreen, (Cist_X1+4), iYVar, (Cist_X2-4), (Cist_Y2-4));
      // [2] - neuen Bereich zeichnen
      iPresssure_TmpContent = iPressure_ContentInLit;
      iYVar =  (Cist_Y2-4) - iPresssure_TmpContent/76;
      oView.DrawRectangle(OledShow::eMainScreen, (Cist_X1+4), iYVar, (Cist_X2-4), (Cist_Y2-4));
    }
    oView.WriteValue12(OledShow::eMainScreen, (Cist_X1 + 10), (Cist_Y1 - 15), iPressure_ContentInLit);


    // MainScreen2nd ULTRASCHALL
    // gemessenen Abstand lesen
    iDistanceInCm = ultrasonic.GetDistanceInCm();
    iRawDistanceInCm = ultrasonic.GetRawDistanceInCm();
    iContentInLit = ultrasonic.GetContentInLit();

    if(iTmpContent != iContentInLit) {
        // [1] - alten Bereich löschen
      iYVar =  (Cist_Y2-4) - iTmpContent/76;
      oView.ClearRectangle(OledShow::eMainScreen2nd, (Cist_X1+4), iYVar, (Cist_X2-4), (Cist_Y2-4));
      // [2] - neuen Bereich zeichnen
      iTmpContent = iContentInLit;
      iYVar =  (Cist_Y2-4) - iTmpContent/76;
      oView.DrawRectangle(OledShow::eMainScreen2nd, (Cist_X1+4), iYVar, (Cist_X2-4), (Cist_Y2-4));
    }
    oView.WriteValue12(OledShow::eMainScreen2nd, (Cist_X1 + 10), (Cist_Y1 - 15), iContentInLit);

    // Statusscreen
    oView.WriteValue(OledShow::eStatusScreen, 10, 30, iDistanceInCm);
    oView.WriteValue(OledShow::eStatusScreen, 10, 70, iRawDistanceInCm);
    oView.WriteValue(OledShow::eStatusScreen, 10,110, iContentInLit);

    // Infoscreen
    //oView.WriteValue(OledShow::eStatusScreen, 10, 30, iDistanceInCm);
    uint16_t iFillState = trafficlight.GetFillState();
    switch (iFillState)  {
      case TrafficLight::eCisternEmpty:
        oView.Write(OledShow::eInfoScreen, 10, 30, "empty");
      break;
      case TrafficLight::eCisternWarn:
        oView.Write(OledShow::eInfoScreen, 10, 30, "warn ");
      break;
      case TrafficLight::eCisternNormal:
        oView.Write(OledShow::eInfoScreen, 10, 30, "well ");
      break;
      case TrafficLight::eCisternFull:
      default:
        oView.Write(OledShow::eInfoScreen, 10, 30, "full ");
      break;
    }

    // S1 - Taster
    // Screen schalten
    uint16_t iLeftBtn = oLaB.GetLeftButton();

    if(!iLeftBtn && iLeftBtn != iTmpLeftBtn) {
      cout << "main_cpp: screen: " << iScreen << endl;
      if (iScreen < OledShow::eInfoScreen)
        iScreen++;
      else
        iScreen =  OledShow::eMainScreen;
    }
    iTmpLeftBtn = iLeftBtn;

    /// Show Screen
    switch (iScreen) {
      case  OledShow::eMainScreen:
        oView.Show(OledShow::eMainScreen);
      break;
      case  OledShow::eMainScreen2nd:
        oView.Show(OledShow::eMainScreen2nd);
      break;
      case  OledShow::eStatusScreen:
        oView.Show(OledShow::eStatusScreen);
      break;
      case  OledShow::eInfoScreen:
        oView.Show(OledShow::eInfoScreen);
      break;
      default:
        cout << "main_cpp: Screen not avail" << endl;
      break;
    }


    // ====================================================================
    // Befüllung
    if (oLaB.GetRightSwitch() != bSwitch) {
      bSwitch = oLaB.GetRightSwitch();
      if (bSwitch == false) {
        // Gesperrt
        cout << "Befüllung gesperrt" << endl;
        digitalWrite(REL_LEFT,1);
        digitalWrite(REL_RIGHT,1);
        oLaB.SwitchRedLed(true);
      }
    }
    ///
    /*
    if (oLaB.GetRightSwitch() == true) {
      oLaB.SwitchRedLed(false);

      if(trafficlight.GetFillState() == TrafficLight::eCisternEmpty) {
        digitalWrite(REL_LEFT,1);
        digitalWrite(REL_RIGHT,1);
      }
      else {
        digitalWrite(REL_LEFT,0);
        digitalWrite(REL_RIGHT,0);
      }
    }
    */
    // S2 - Taster
    // Screen schalten
    if (bSwitch) {
      uint16_t iRightBtn = oLaB.GetRightButton();

      if(!iRightBtn && iRightBtn != iTmpRightBtn) {
        bRelSate = !bRelSate;
        cout << "main_cpp: toggle Relais: " << bRelSate << endl;

        digitalWrite(REL_LEFT,bRelSate);
        digitalWrite(REL_RIGHT,bRelSate);
      }
      oLaB.SwitchRedLed(!bRelSate);
      iTmpRightBtn = iRightBtn;
    }
  }
  return(0);
}
