#ifndef __CCULTRASONIC_H__
#define __CCULTRASONIC_H__

#include <wiringPi.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <thread>
#include <atomic>
#include <exception>
#include <stdexcept>
#include <deque>
#include <vector>
#include <mutex>
#include <numeric> // Für std::accumulate

#include "CcHandleFile.h"

// ULTRASCHALL
// wiringpi
#define GPIO_TRIGGER     27    // GPIO.27
#define GPIO_ECHO         0    // GPIO.0

#define THREAD_MEASFREQU_SEC        1    // Default: jede Sekunde messen
// Beitrag https://wolles-elektronikkiste.de/hc-sr04-und-jsn-sr04t-2-0-abstandssensoren
#define MEASURE_TRIGGERON_MICROSEC  20   // Default: 20 microsec
#define CISTERNE_DIAMETER_CM       200   // Default: Durchmesser Zisterne
#define CISTERNE_HIGHT_CM          218   // Default: Höhe Zisterne
#define ANZVALUES_MOVINGAVERAGE     80   // Default: Gleitender Durchschnitt

class Ultrasonic {
  public:
    Ultrasonic();
    ~Ultrasonic();
    void DistanceMeasurement(void);
    uint16_t GetDistanceInCm(void);
    uint16_t GetRawDistanceInCm(void);
    uint16_t GetContentInLit(void);

  private:
    void     recordPulseLength(void);
    uint16_t calcContent(uint16_t iDistance);
    void     saveDistance(uint16_t iDistance);

    // Messung
    volatile long m_lStartTimeUsec;
    volatile long m_lEndTimeUsec;
    long m_lTravelTimeUsec;
    long m_lNow;
    uint32_t m_iTimeOut;

    // Abstand Sensor - Objekt in cm
    uint16_t m_iDistance_cm;
    // Inhalts Berechnung
    uint16_t m_iVolume_Lit;       // Füllstand / Restmenge / Inhalt
    uint16_t m_iDiameter_cm;      // Durchmesser
    uint16_t m_iHight_Cm;         // Höhe

    // IOs
    uint16_t m_iTrigger;
    uint16_t m_iEcho;

    // Berechnung des gleitenden Mittelwertes über 40 Werte
    uint16_t m_iAnzValues;         // Anzahl Werte
    // Messfrequenz
    uint16_t m_iMeasureFrequency;  // so oft wird gemessen (in Sekunden)
    uint16_t m_iTriggerOnMicrosec; // TriggerOn Time

    std::deque<uint16_t> m_oiDistances;
    std::mutex m_mtx;
    std::atomic<bool> m_bRunning;
    std::thread MeasureThread;
    //FileHandler& cfgfileHandler;

    // Config File
    std::string m_strCfgPath;                           // full path

};

#endif // __CCULTRASONIC_H__
