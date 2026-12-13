
//------------------------------------------------------------------------
// GitHub Repo
// (c) by GrSoft
//------------------------------------------------------------------------
/// Revision: 0.1
/// Date:     2024/12/20
/// Author:   GRIMM Rolf
/// Funktion: Treiber für AMPEL Leds
//------------------------------------------------------------------------
#include "CcTrafficLight.h"

using namespace std;

/// @brief
TrafficLight::TrafficLight() {
  // GPIOS
  cout << "create trafficlight" << endl;

  iGPIOLedGreen  = LEDGREEN;
  iGPIOLedRed    = LEDRED;
  iGPIOLedYellow = LEDYELLOW;

  pinMode(iGPIOLedGreen, OUTPUT);
  pinMode(iGPIOLedRed, OUTPUT);
  pinMode(iGPIOLedYellow, OUTPUT);
  digitalWrite(iGPIOLedGreen, LOW);
  digitalWrite(iGPIOLedRed, LOW);
  digitalWrite(iGPIOLedYellow, LOW);

  m_iContentTmp = 0;

  int16_t iTmpValue = 0;

  m_strCfgPath = "/home/rolfgrimm/Git/raspi4-cistern/app/CisternConfig.txt";
  m_iContentEmpty_Lit = CONTENT_EMPTY_LIT;      // Zisterne Leer : bei 500 Liter
  m_iContentWarning_Lit = CONTENT_WARNING_LIT;  // Zisterne Warnung : bei 1500 Liter
  m_iContentFull_lit = CONTENT_FULL_LIT;        // Zisterne Voll : bei 4500 Liter

  FileHandler configfile(m_strCfgPath);
  // Defaults auslesem
  if (iTmpValue = configfile.readkeydata("cisternempty_lit"))
    m_iContentEmpty_Lit = iTmpValue;
  if (iTmpValue = configfile.readkeydata("cisternwarning_lit"))
    m_iContentWarning_Lit = iTmpValue;
  if (iTmpValue = configfile.readkeydata("cisternfull_lit"))
    m_iContentFull_lit = iTmpValue;

  // Starten des parallelen Threads
  m_bTlRunning = true;
  TrafficThread = std::thread(&TrafficLight::trafficlightcontrol, this);

  cout << "trafficlight created" << endl;

}

/// @brief
TrafficLight::~TrafficLight() {
  m_bTlRunning = false;
  if (TrafficThread.joinable()) {
    TrafficThread.join();
  }
}
/// @brief
void TrafficLight::green() {
  digitalWrite(iGPIOLedGreen, HIGH);
  digitalWrite(iGPIOLedRed, LOW);
  digitalWrite(iGPIOLedYellow, LOW);
}

/// @brief
void TrafficLight::red() {
  digitalWrite(iGPIOLedGreen, LOW);
  digitalWrite(iGPIOLedRed, HIGH);
  digitalWrite(iGPIOLedYellow, LOW);
}

/// @brief
void TrafficLight::yellow() {
  digitalWrite(iGPIOLedGreen, LOW);
  digitalWrite(iGPIOLedRed, LOW);
  digitalWrite(iGPIOLedYellow, HIGH);
}

/// @brief Main Thread - Ampel
void TrafficLight::trafficlightcontrol(void) {
//  std::lock_guard<std::mutex> lock(m_Mtx);
  try {
    while (m_bTlRunning) {
      //cout << "trafficlightcontrol" << endl;

      if (m_iBlinkActive) {
        m_iBlinkCounter++;
        switch (m_iBlinkCounter) {
          case 0:
            digitalWrite(iGPIOLedGreen, LOW);
          break;
          case 1:
            digitalWrite(iGPIOLedGreen, LOW);
          break;
          case 2:
            digitalWrite(iGPIOLedGreen, HIGH);
          break;
          default:
            digitalWrite(iGPIOLedGreen, HIGH);
            m_iBlinkCounter = 0;
          break;
        }
      }

      std::this_thread::sleep_for(std::chrono::seconds(1)); // x Sekunde warten
    }
  } catch (const std::exception& e) {
    std::cerr << "Exception im Thread: " << e.what() << std::endl;
    m_bTlRunning = false;
  }
}

/// @brief
/// @param iContent
/// @param bForce
/// @return
uint16_t TrafficLight::SwitchTrafficLight(uint16_t iContent, bool bForce) {

  if(iContent != m_iContentTmp) {
    m_iContentTmp = iContent;

    if(iContent <= m_iContentEmpty_Lit) {
      //cout << "Zisterne ist leer" << endl;
      iFillingState = TrafficLight::eCisternEmpty;
      m_iBlinkActive = 0;
      TrafficLight::red();
    }
    else if(iContent > m_iContentEmpty_Lit && iContent <= m_iContentWarning_Lit) {
      iFillingState = TrafficLight::eCisternWarn;
      //cout << "Zisterne ist im Warnbereich" << endl;
      m_iBlinkActive = 0;
      TrafficLight::yellow();
    }
    else if(iContent > m_iContentWarning_Lit && iContent <= m_iContentFull_lit) {
      iFillingState = TrafficLight::eCisternNormal;
      //cout << "Zisterne ist im Wohlfühlbereich" << endl;
      m_iBlinkActive = 1;
      m_iBlinkCounter = 0;
      TrafficLight::green();
    }
    else if(iContent > m_iContentFull_lit) {
      iFillingState = TrafficLight::eCisternFull;
      //cout << "Zisterne ist Voll" << endl;
      m_iBlinkActive = 0;
      TrafficLight::green();
    }
    else {
      iFillingState = TrafficLight::eCisternMax;
      //cout << "ZUstand nicht definiert" << endl;
    }
  }
  return 1;
}

/// @brief
/// @param
/// @return
uint16_t TrafficLight::GetFillState(void) {
  return iFillingState;
}
// END
