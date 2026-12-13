#ifndef __TRAFFICLIGHT_H__
#define __TRAFFICLIGHT_H__
#include "wiringPi.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <stdio.h>
#include <map>
#include <thread>
#include <atomic>
#include <deque>
#include <mutex>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#include "CcHandleFile.h"

// AMPEL
#define LEDRED      23   // GPIO.23
#define LEDYELLOW   24   // GPIO.24
#define LEDGREEN    25   // GPIO.25

#define CONTENT_EMPTY_LIT     500  // Zisterne Leer : bei 500 Liter
#define CONTENT_WARNING_LIT  1500  // Zisterne Warnung : bei 1500 Liter
#define CONTENT_FULL_LIT     4500  // Zisterne Voll : bei 4500 Liter


class TrafficLight {
  public:

    enum FillState {
      eCisternEmpty,      // Zisterne ist Leer < CONTENT_EMPTY_LIT Liter
      eCisternWarn,       // Zisterne Warnung  < CONTENT_WARNING_LIT Liter
      eCisternNormal,     // Zisterne ist im Normalbereich
      eCisternFull,       // Zisterne ist Leer < CONTENT_FULL_LIT Liter
      eCisternMax,        // max enum
    };

    TrafficLight();
    ~TrafficLight();
    uint16_t SwitchTrafficLight(uint16_t iContent, bool bForce);
    uint16_t GetFillState(void);

  protected:

  private:
    void green();
    void red();
    void yellow();
    void trafficlightcontrol(void);

    // Inhalts Berechnung
    uint16_t m_iContentEmpty_Lit;      // Zisterne Leer
    uint16_t m_iContentWarning_Lit;    // Zisterne Warnung
    uint16_t m_iContentFull_lit;       // Zisterne Voll
    uint16_t m_iContentTmp;            // Merker Füllstand
    uint16_t m_iBlinkActive;           // Grün blinken
    uint16_t m_iBlinkCounter;          // Grün blinken
    // GPIOs
    uint16_t iGPIOLedGreen;
    uint16_t iGPIOLedRed;
    uint16_t iGPIOLedYellow;

    // Füllzustand
    uint16_t iFillingState;

    // Config File
    std::string m_strCfgPath;                           // full path

    // Thread
    std::mutex m_Mtx;
    std::atomic<bool> m_bTlRunning;
    std::thread TrafficThread;
};

#endif  // __TRAFFICLIGHT_H__
