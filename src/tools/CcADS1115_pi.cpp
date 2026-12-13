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

#include "../config.h"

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
  writeBuf[1] = 0b11000010; // 0xC2 single shot off
  // bit 15 flag bit for single shot not used here
  // Bits 14-12 input selection:
  // 100 ANC0; 101 ANC1; 110 ANC2; 111 ANC3
  // Bits 11-9 Amp gain. Default to 010 here 001 P19
  // Bit 8 Operational mode of the ADS1115.
  // 0 : Continuous conversion mode
  // 1 : Power-down single-shot mode (default)

  writeBuf[2] = 0b10000101; // bits 7-0  0x85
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

      // read conversion register
      if (read(fd, readBuf, 2) != 2) {
        perror("Read conversion");
        exit(-1);
      }

      // could also multiply by 256 then add readBuf[1]
      val = readBuf[0] << 8 | readBuf[1];

      // with +- LSB sometimes generates very low neg number.
      if (val < 0)   val = 0;
      myfloat = val * VPS; // convert to voltage
/*
      std::cout << "Conversion: HEX 0x" << std::hex
                << std::setw(2) << std::setfill('0') << val
                << std::dec << " DEC " << val << " "
                << std::fixed << std::setprecision(3) << myfloat << " volts." << std::endl;
*/
      // Wasserhöhe in cm
      /*
      if(myfloat > 1.3)
        myfloat -= 1.3;
      else
        myfloat = 0;
      */
      // Messbereich 1,3V (0L) 1,95V (4400L)
      m_iCisternFillLevelInLit = myfloat * 4400.0;   // 1V --> 4400 Liter
      saveVolumeInLit(m_iCisternFillLevelInLit);
      // Messbereich 1,3V (0L) 1,95V (4400L)

      /*
      m_iCisternWaterLevelInCm = (myfloat * 200) - 114;  // eigentlich 106 ..
      std::cout << "Wasserhoehe: " << m_iCisternWaterLevelInCm << "cm" << std::endl;
      // Füllstand in Liter
      m_iCisternFillLevelInLit = (m_iCisternWaterLevelInCm * 3.14 * (100 * 100)) /1000;
      std::cout << "Inhalt: " << m_iCisternFillLevelInLit << " Liter" << std::endl;
      */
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
  if (m_oiPressureDist.size() == 10) {
    m_oiPressureDist.pop_front(); // Entferne den ältesten Wert
  }
  m_oiPressureDist.push_back(iLiter); // Füge den neuen Wert hinzu
}

uint16_t ADS1115pi::GetContentInLit(void) {
  std::unique_lock<std::mutex> lock(m_mtx);

  uint16_t iSumm = std::accumulate(m_oiPressureDist.begin(), m_oiPressureDist.end(), 0.0);
  if(iSumm > 0 & m_oiPressureDist.size() > 0)
    return (iSumm / m_oiPressureDist.size());
  else
    return (1);

  //return (m_iCisternFillLevelInLit);
}

/// end of ADS1115
