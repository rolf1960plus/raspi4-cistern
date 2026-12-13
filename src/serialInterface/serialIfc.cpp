#include <wiringPi.h>
#include <wiringSerial.h>
#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <exception>
#include <stdexcept>
#include "serialIfc.h"

// Konstruktor
SerialReader::SerialReader(const std::string& port, int baudRate) : running(true), serialData(0) {
  fd = serialOpen(port.c_str(), baudRate);
  if (fd < 0) {
    throw std::runtime_error("Fehler beim Öffnen der seriellen Schnittstelle");
  }
  // Starten des parallelen Threads
  serial_thread = std::thread(&SerialReader::read_serial, this);
}

SerialReader::~SerialReader() {
  running = false;
  if (serial_thread.joinable()) {
    serial_thread.join();
  }
  serialClose(fd);
}

void SerialReader::process() {
  // Main Loop zum Verarbeiten der seriellen Daten
  while (running) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
  }
}

void SerialReader::read_serial() {
  int iIdx;

  try {
    while (running) {
      iIdx = 0;
      while ( (acDistance[0] = serialGetchar(fd)) != UART_HEADER) {
        // wait ..
      };
      for(int iIdx = 1; iIdx < 4; iIdx++)
         acDistance[iIdx] = serialGetchar(fd);
      // Fertig

      serialFlush(fd);

      int iCheck = 0;
      // Byte       Header DATA_H DATA_L  SUM   Header
      //        -------------------------------------------
      //           | 0xFF | 0x00 | 0x55 | 0x56 | 0xFF |
      //        -------------------------------------------
      // index -       0      1      2      3
      if(acDistance[0] == UART_HEADER) {
        iCheck = (acDistance[0] + acDistance[1] + acDistance[2]) & 0x00FF;
        if (iCheck == acDistance[3]) {
          serialData = (acDistance[1] * 256) + acDistance[2];
          std::cout << "  Distanz: " << serialData << " mm" << std::endl;
        }
      }
      std::this_thread::sleep_for(std::chrono::seconds(1)); // 1 Sekunde warten
    }
  } catch (const std::exception& e) {
    std::cerr << "Exception im Thread: " << e.what() << std::endl;
    running = false;
  }
}
/*
int SerialReader::main() {
  try {
    SerialReader reader("/dev/serial0", 9600);
    reader.process();
  } catch (const std::exception& e) {
    std::cerr << "Exception im Hauptprogramm: " << e.what() << std::endl;
    return 1;
  }
  return 0;
}
*/






















/*

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <atomic>
#include <exception> // Für generelles Exception-Handling
#include <stdexcept> // Für spezifische Standardausnahmen (optional)
#include <wiringPi.h>
#include <wiringSerial.h>
#include "serialIfc.h"


// Header DATA_H DATA_L    SUM
//   0xFF   0x07   0xA1   0xA7
#define UART_HEADER  0xFF
// Globale Variable für die serielle Daten
std::atomic<bool> running(true);
//std::string serial_data = "";
int m_iDistanceTS;

SerialIfc::SerialIfc() {};
SerialIfc::~SerialIfc() {};

// Beispiel-Funktion, die im zweiten Thread ausgeführt wird
void readDistance(int fd) {
  int iIdx;
  char acDistance[4];

  try {
    for(int iIdx = 0; iIdx < 4; iIdx++)
      acDistance[iIdx] = 0;

    while (running) {
      iIdx = 0;
      while ( (acDistance[0] = serialGetchar(fd)) != UART_HEADER) {
        // wait ..
      };
      for(int iIdx = 1; iIdx < 4; iIdx++)
         acDistance[iIdx] = serialGetchar(fd);
      // Fertig

      serialFlush(fd);

      int iCheck = 0;
      // Byte       Header DATA_H DATA_L  SUM   Header
      //        -------------------------------------------
      //           | 0xFF | 0x00 | 0x55 | 0x56 | 0xFF |
      //        -------------------------------------------
      // index -       0      1      2      3
      if(acDistance[0] == UART_HEADER) {
        iCheck = (acDistance[0] + acDistance[1] + acDistance[2]) & 0x00FF;
        if (iCheck == acDistance[3]) {
          m_iDistanceTS = (acDistance[1] * 256) + acDistance[2];
          std::cout << "  Distanz: " << m_iDistanceTS << " mm" << std::endl;
        }
      }
    }
      std::this_thread::sleep_for(std::chrono::seconds(1)); // 1 Sekunde warten
  } catch (const std::exception& e) {
    std::cerr << "Exception im Thread: " << e.what() << std::endl;
    running = false;
  }
}


void SerialIfc::serialInit(void) {
  int uart_fd;
  try {

    if ((uart_fd = serialOpen("/dev/ttyS0", 9600)) < 0) {
      std::cerr << "Unable to open UART device!" << std::endl;
      return;
    }
    // Erstellen und Starten des LeseThreads
    //std::thread thread(readDistance);
    std::thread serial_thread(readDistance, uart_fd);
  } catch (const std::exception& e) {
     std::cerr << "Exception im Hauptprogramm: " << e.what() << std::endl;
     return;
  }
}

int SerialIfc::getDistanceInMm(void) {
  // aktuelle Distanz lesen
  return (m_iDistanceTS);
}
*/
