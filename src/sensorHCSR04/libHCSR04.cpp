#include <wiringPi.h>
#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <exception>
#include <stdexcept>
#include "libHCSR04.h"
using namespace std;

HCSR04::HCSR04() {
  m_iTrigger = GPIO_TRIGGER;
  m_iEcho = GPIO_ECHO;
  pinMode(m_iTrigger, OUTPUT);
  pinMode(m_iEcho, INPUT);
  digitalWrite(m_iTrigger, LOW);
  m_iTimeOut = 1000000;
  delay(500);

  // Starten des parallelen Threads
  MeasureThread = std::thread(&HCSR04::DistanceMeasurement, this);
}

HCSR04::~HCSR04(){}

void HCSR04::recordPulseLength() {
  m_lStartTimeUsec = micros();
  while ( digitalRead(m_iEcho) == HIGH );
  m_lEndTimeUsec = micros();
}

void HCSR04::DistanceMeasurement() {

  try {
    while (running) {
      //               ____________
      // trigger _____|            |____________________
      //                  t/µs

      digitalWrite(m_iTrigger, HIGH);
      //delayMicroseconds(10);          // Originalwert
      delayMicroseconds(20);            // Beitrag https://wolles-elektronikkiste.de/hc-sr04-und-jsn-sr04t-2-0-abstandssensoren
      digitalWrite(m_iTrigger, LOW);

      now=micros();

      while (digitalRead(m_iEcho) == LOW && micros()-now<m_iTimeOut);
      //m_lStartTimeUsec = micros();
      //while ( digitalRead(m_iEcho) == HIGH );
      //m_lEndTimeUsec = micros();
      recordPulseLength();

      m_lTravelTimeUsec = m_lEndTimeUsec - m_lStartTimeUsec;
      m_idDistanceMeters = 100*((m_lTravelTimeUsec/1000000.0)*340.29)/2;

      cout << "Distance is " << m_idDistanceMeters << " cm." << endl;

      std::this_thread::sleep_for(std::chrono::seconds(1)); // 1 Sekunde warten
    }
  } catch (const std::exception& e) {
    std::cerr << "Exception im Thread: " << e.what() << std::endl;
    running = false;
  }
}

double HCSR04::GetDistanceInm(void) {
  return(m_idDistanceMeters);
}
