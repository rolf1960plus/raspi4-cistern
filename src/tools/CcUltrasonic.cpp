/// Messung
#include "CcUltrasonic.h"

#define WITH_SENSOR

using namespace std;

/// @brief // Konstruktor
Ultrasonic::Ultrasonic() {
  // IO - Konfiguration
  m_iTrigger = GPIO_TRIGGER;
  m_iEcho = GPIO_ECHO;
  pinMode(m_iTrigger, OUTPUT);
  pinMode(m_iEcho, INPUT);
  digitalWrite(m_iTrigger, LOW);

  m_iTimeOut = 1000000;
  //delay(500);

  int16_t iTmpValue = 0;
  m_strCfgPath = "/home/rolfgrimm/Git/raspi4-cistern/app/CisternConfig.txt";
  m_iDiameter_cm = CISTERNE_DIAMETER_CM;  // Default: Durchmesser Zisterne
  m_iHight_Cm = CISTERNE_HIGHT_CM;  // Default: Höhe Zisterne
  m_iAnzValues = ANZVALUES_MOVINGAVERAGE;   // Anzahl Werte für den gleitenden Mittelwert.
  m_iMeasureFrequency = THREAD_MEASFREQU_SEC;  // Messintervall in sec
  m_iTriggerOnMicrosec = MEASURE_TRIGGERON_MICROSEC;  // Trigger = ON in microsec

  FileHandler configfile(m_strCfgPath);
  // Defaults auslesem
  // Durchmesser
  if (iTmpValue = configfile.readkeydata("diameter_cm"))
    m_iDiameter_cm = iTmpValue;
  // Höhe
  if (iTmpValue = configfile.readkeydata("hight_cm"))
    m_iHight_Cm = iTmpValue;
  // Anzahl Werte für den gleitenden Mittelwert
  if (iTmpValue = configfile.readkeydata("numberofvalues_nb"))
    m_iAnzValues = iTmpValue;
  // so oft wird gemessen (in Sekunden)
  if (iTmpValue = configfile.readkeydata("measurefrequ_sec"))
    m_iMeasureFrequency = iTmpValue;
  // so lange ist der Trigger = ON (in microsec)
  if (iTmpValue = configfile.readkeydata("triggeron_microsec"))
    m_iTriggerOnMicrosec = iTmpValue;

  // Starten des parallelen Threads
  MeasureThread = std::thread(&Ultrasonic::DistanceMeasurement, this);
}

/// @brief
Ultrasonic::~Ultrasonic(){
  m_bRunning = false;
  if (MeasureThread.joinable()) {
    MeasureThread.join();
  }
}

/// @brief  Inhalt Berechnen
/// @param  iDistance
/// @return Volumen in Liter
uint16_t Ultrasonic::calcContent(uint16_t iDistance) {
  uint16_t iRadius = m_iDiameter_cm/2;
  uint16_t iHoehe = m_iHight_Cm;

  if (iDistance > iHoehe)
    iDistance = iHoehe;
  int iVolume = 3.14 * (iRadius * iRadius) * (iHoehe - iDistance);  // ccm
  iVolume = iVolume/1000;                                               // Liter
  return iVolume;
}


/// @brief Map -Beechnung des gleitenden Mittelwertes- befüllen
/// @param dDistance
void Ultrasonic::saveDistance(uint16_t iDistance) {
  if (m_oiDistances.size() == m_iAnzValues) {
    m_oiDistances.pop_front(); // Entferne den ältesten Wert
  }
  m_oiDistances.push_back(iDistance); // Füge den neuen Wert hinzu
}

/// @brief Messung
void Ultrasonic::recordPulseLength() {
  m_lStartTimeUsec = micros();
  while ( digitalRead(m_iEcho) == HIGH );
  m_lEndTimeUsec = micros();
}

/// @brief Main Thread - Füllstand
///        jede S
void Ultrasonic::DistanceMeasurement() {

  try {
    while (m_bRunning) {
      //               ____________
      // trigger _____|            |____________________
      //                  t/µs
      //cout << "<ultrasonic>" << " start measure" << endl;

#ifdef WITH_SENSOR
      digitalWrite(m_iTrigger, HIGH);
      //delayMicroseconds(10);          // Originalwert
      delayMicroseconds(m_iTriggerOnMicrosec);
      digitalWrite(m_iTrigger, LOW);

      m_lNow = micros();

      while (digitalRead(m_iEcho) == LOW && micros()-m_lNow<m_iTimeOut);
      recordPulseLength();

      m_lTravelTimeUsec = m_lEndTimeUsec - m_lStartTimeUsec;
      uint16_t iTmpDistance = 100*((m_lTravelTimeUsec/1000000.0)*340.29)/2;

#else
      uint16_t iTmpDistance = 100;
#endif
      //cout << "<ultrasonic>" << " stop measure" << endl;

      // Abweichung zum letzten Wert berechnen
      m_iDistance_cm = iTmpDistance;
      saveDistance(m_iDistance_cm);                      // Mittelwert
      m_iVolume_Lit = calcContent(GetDistanceInCm());    // Restmenge in Liter


      // cout << "Distance is " << m_dDistance_cm << " cm." << endl;

      std::this_thread::sleep_for(std::chrono::seconds(m_iMeasureFrequency)); // x Sekunde warten
    }
  } catch (const std::exception& e) {
    std::cerr << "Exception im Thread: " << e.what() << std::endl;
    m_bRunning = false;
  }
}

/// @brief
/// @param
/// @return
uint16_t Ultrasonic::GetDistanceInCm(void) {
  std::unique_lock<std::mutex> lock(m_mtx);
  uint16_t iSumm = std::accumulate(m_oiDistances.begin(), m_oiDistances.end(), 0.0);
  if(iSumm > 0 & m_oiDistances.size() > 0)
    return (iSumm / m_oiDistances.size());
  else
    return (1);
}

/// @brief
/// @param
/// @return
uint16_t Ultrasonic::GetRawDistanceInCm(void) {
  std::unique_lock<std::mutex> lock(m_mtx);
  return (m_iDistance_cm);
}

/// @brief
/// @param
/// @return
uint16_t Ultrasonic::GetContentInLit(void) {
  std::unique_lock<std::mutex> lock(m_mtx);
  return (m_iVolume_Lit);
}
