
#ifndef __CCADS1115_PI_H__
#define __CCADS1115_PI_H__

#include <wiringPi.h>
#include <iostream>
#include <iomanip>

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

// Connect ADDR to GRD.
// Setup to use ADC0 single ended



class ADS1115pi {
public:
  ADS1115pi();
  ~ADS1115pi();
  void PressureMeasurement();
  bool begin(void);

  uint16_t GetContentInLit(void);


private:
  void saveVolumeInLit(uint16_t iLiter);

  // Berechnung des gleitenden Mittelwertes über 40 Werte
  uint16_t m_iAnzValues;         // Anzahl Werte
  // Messfrequenz
  uint16_t m_iMeasureFrequency;        // so oft wird gemessen (in Sekunden)
  uint16_t m_iCisternWaterLevelInCm;   // Wasserhöhe in cm
  uint16_t m_iCisternFillLevelInLit;   // Füllstand in Liter

  uint8_t fd;
  uint8_t reg = 0x00;

  // Note PCF8591 defaults to 0x48!
  int asd_address = 0x48;
  int16_t val;
  uint8_t writeBuf[3];
  uint8_t readBuf[2];
  float myfloat;

  const float VPS = 4.096 / 32768.0; // volts per step

  ///Druckmessung
  // Druck wird zyklisch in einem thread gemessen
  std::deque<uint16_t> m_oiPressureDist;
  std::mutex m_mtx;
  std::atomic<bool> m_bRunning;
  std::thread PressureThread;

};

#endif  // __CCADS1115_PI_H__
