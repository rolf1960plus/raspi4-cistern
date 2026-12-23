// asd1115.c read TMP37 temperature sensor ANC0
// operates in continuous mode
// pull up resistors in module caused problems
// used level translator - operated ADS1115 at 5V
// by Lewis Loflin lewis@bvu.net
// www.bristolwatch.com
// http://www.bristolwatch.com/rpi/ads1115.html

#include "CcADS1115_pi.h"
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>        // read/write usleep
#include <stdlib.h>        // exit function
#include <inttypes.h>      // uint8_t, etc
#include <sys/ioctl.h>
#include <linux/i2c-dev.h> // I2C bus definitions
#include <cmath>
#include <iomanip>
#include <algorithm>

#include "../config.h"

constexpr float ADC_FS = 6.144f;
constexpr float SHUNT = 150.0f;
constexpr float SENSOR_MAX_CM = 500.0f;
constexpr float ZISTERNE_MAX_CM = 150.0f;
constexpr float DURCHMESSER_CM = 200.0f;

// Kalibrierung anhand zweier Messpunkte
constexpr float ADC_POINT_1 = 7040.0f;
constexpr float HEIGHT_POINT_1 = 20.0f;
constexpr float ADC_POINT_2 = 8317.0f;
constexpr float HEIGHT_POINT_2 = 130.0f;

///Konstruktor
// Standard I2C-Device am Raspberry PI4 öffnen
// und mit dem ADS1115 verbinden - Adresse = 0x48 /fix
ADS1115pi::ADS1115pi() {
  // open device on /dev/i2c-1 the default on Raspberry Pi B
  if ((fd = open("/dev/i2c-1", O_RDWR)) < 0) {
    printf("Error: Couldn't open device! %d\n", fd);
    exit (1);
  }

  // connect to ADS1115 as i2c slave
  if (ioctl(fd, I2C_SLAVE, asd_address) < 0) {
    printf("Error: Couldn't find device on address!\n");
    exit (1);
  }

  m_iMeasureFrequency = 2;  // Messintervall in sec

  // set config register and start conversion
  // AIN0 and GND, 4.096v, 128s/s
  // Refer to page 19 area of spec sheet
  writeBuf[0] = 1; // config register is 1
  writeBuf[1] = 0xC4; // 0xC2 single shot off
  // bit 15 flag bit for single shot not used here
  // Bits 14-12 input selection:
  // 100 ANC0; 101 ANC1; 110 ANC2; 111 ANC3
  // Bits 11-9 Amp gain. Default to 010 here 001 P19
  // Bit 8 Operational mode of the ADS1115.
  // 0 : Continuous conversion mode
  // 1 : Power-down single-shot mode (default)

  writeBuf[2] = 0x83; // bits 7-0  0x85
  // Bits 7-5 data rate default to 100 for 128SPS
  // Bits 4-0  comparator functions see spec sheet.

  // begin conversion
  if (write(fd, writeBuf, 3) != 3) {
    perror("Write to register 1");
    exit (1);
  }
  sleep(1);
  printf("ASD1115 - kontinuierlich auslesen.\n");

  // errechnete Werte
  m_iCisternWaterLevelInCm = 0;   // Wasserhöhe in cm
  m_iCisternFillLevelInLit = 0;   // Füllstand in Liter

  m_bRunning = true;
  // Starten des parallelen Threads
  PressureThread = std::thread(&ADS1115pi::PressureMeasurement, this);
}

// Destruktor
ADS1115pi::~ADS1115pi() {
  // power down ASD1115
  writeBuf[0] = 1;          // config register is 1
  writeBuf[1] = 0b11000011; // bit 15-8 0xC3 single shot on
  writeBuf[2] = 0b10000101; // bits 7-0  0x85
  if (write(fd, writeBuf, 3) != 3) {
    perror("Write to register 1");
    exit (1);
  }
  close(fd);
}

///
// The resolution of the ADC in single ended mode
// we have 15 bit rather than 16 bit resolution,
// the 16th bit being the sign of the differential
// reading.
bool ADS1115pi::begin() {
  // set pointer to 0
  readBuf[0] = 0;
  if (write(fd, readBuf, 1) != 1) {
    perror("Write register select");
    exit(-1);
  }
  return true;
}

///Druckmessung
void ADS1115pi::PressureMeasurement() {
  try {
    while (m_bRunning) {

      if (write(fd, &reg, 1) != 1) {
        perror("ADS1115 Registerauswahl");
        continue;
      }
      // read conversion register
      if (read(fd, readBuf, 2) != 2) {
        perror("Read conversion");
        exit(-1);
      }

/*
      // could also multiply by 256 then add readBuf[1]
      val = readBuf[0] << 8 | readBuf[1];

      // with +- LSB sometimes generates very low neg number.
      // val ist der Digitwert des AD-Wandlers
      if (val < 0)   val = 0;
*/
      // COPILOT
      uint16_t raw = (static_cast<uint16_t>(static_cast<uint8_t>(readBuf[0])) << 8) | static_cast<uint8_t>(readBuf[1]);
      int16_t adcValue = static_cast<int16_t>(raw);
      if (adcValue < 0) adcValue = 0;
      val = adcValue;

      ///2026-12-21-gr:
      // aus dem Digit Wert die spannung berechnen.
      // Warum habe ich 4,096 V gewählt?
      // Drucksensor: 4–20 mA / Messwiderstand: 150 Ω / Spannung am ADC: 0,6–3,0 V
      // Damit ist der Messbereich von ±4,096 V gut geeignet.
      float fUinVolt = (float)val * ADC_FS / 32768.0f;

      // Höhe/cm
      float fCcurrent = fUinVolt / SHUNT;                  // URI
      //float fHeight = (fCcurrent - 0.004f) / 0.016f * SENSOR_MAX_CM;
      //fHeight = fmaxf(0.0f, fminf(fHeight, ZISTERNE_MAX_CM));

      // Lineare Kalibrierung
      float fHeight =  HEIGHT_POINT_1 + (static_cast<float>(val) - ADC_POINT_1) * (HEIGHT_POINT_2 - HEIGHT_POINT_1) / (ADC_POINT_2 - ADC_POINT_1);
      // Auf Zisternenhoehe begrenzen
      fHeight = std::clamp(fHeight, 0.0f, ZISTERNE_MAX_CM);

      //std::cout << "Height: " << fHeight << "\n";
      std::cout
          << "ADC Rohwert: " << val
          << " | Spannung: " << fUinVolt
          << " V | Strom: " << fCcurrent * 1000.0f
          << " mA | Hoehe: " << fHeight
          << " cm"
          << std::endl;

      // Für die Volumenberechnung ist der Radius erforderlich (r^2);
      float fRradius = DURCHMESSER_CM / 2.0f;
      // Berechnung des Fülstands
      m_iCisternFillLevelInLit = 3.14159265f * fRradius * fRradius * fHeight / 1000.0f;
      // Volumen in Map speichern 
      //saveVolumeInLit(m_iCisternFillLevelInLit);

      if (m_oiPressureDist.size() == 10) {
        m_oiPressureDist.pop_front(); // Entferne den ältesten Wert
      }
      m_oiPressureDist.push_back(m_iCisternFillLevelInLit); // Füge den neuen Wert hinzu

      std::this_thread::sleep_for(std::chrono::seconds(m_iMeasureFrequency)); // x Sekunde warten
    }
  } catch (const std::exception& e) {
    std::cerr << "Exception im Thread: " << e.what() << std::endl;
    m_bRunning = false;
  }
}

/// @brief Map -Beechnung des gleitenden Mittelwertes- befüllen
/// @param dDistance
void ADS1115pi::saveVolumeInLit(uint16_t iLiter) {
  std::unique_lock<std::mutex> lock(m_mtx);

  if (m_oiPressureDist.size() == 10) {
    m_oiPressureDist.pop_front(); // Entferne den ältesten Wert
  }
  m_oiPressureDist.push_back(iLiter); // Füge den neuen Wert hinzu
}

uint16_t ADS1115pi::GetContentInLit(void) {
  std::unique_lock<std::mutex> lock(m_mtx);

  uint16_t iSumm = std::accumulate(m_oiPressureDist.begin(), m_oiPressureDist.end(), 0.0);
  if(iSumm > 0 & m_oiPressureDist.size() > 0)
    //return (iSumm / m_oiPressureDist.size());
    return(m_iCisternFillLevelInLit);
  else
    return (1);

  //return (m_iCisternFillLevelInLit);
}

/// end of ADS1115
