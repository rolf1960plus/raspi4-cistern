#include <wiringPi.h>
#include <wiringSerial.h>
#include <string>
#include <signal.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <atomic>

#include "CcLedAndBtns.h"

/// @brief
CledAndBtn::CledAndBtn() {

  pinMode(SW1_BUTTON, INPUT);
  pullUpDnControl(SW1_BUTTON, PUD_UP);
  pinMode(SW1_SWITCH, INPUT );
  pullUpDnControl(SW1_SWITCH, PUD_UP);

  m_iButtonLeft = digitalRead(SW1_BUTTON);
  m_iSwitchLeft = digitalRead(SW1_SWITCH);

  pinMode(SW2_BUTTON, INPUT );
  pullUpDnControl(SW2_BUTTON, PUD_UP);
  pinMode(SW2_SWITCH, INPUT );
  pullUpDnControl(SW2_SWITCH, PUD_UP);

  m_iButtonRight = digitalRead(SW2_BUTTON);
  m_iSwitchRight = digitalRead(SW2_SWITCH);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  digitalWrite(GREEN_LED,0);
  digitalWrite(RED_LED,0);

  m_iTimerToggle = 0;
  m_bLedRunning = true;

  // Starten des parallelen Threads
  TimerThread = std::thread(&CledAndBtn::ReadIO, this);
}
/// @brief
CledAndBtn::~CledAndBtn() {
}

/// @brief
void CledAndBtn::ToggleGreenLed() {
  if (m_iTimerToggle) {
    m_iTimerToggle = 0;
    digitalWrite(GREEN_LED,0);
  }
  else {
    m_iTimerToggle = 1;
    digitalWrite(GREEN_LED,1);
  }
}

/// @brief
/// @param bOn
void CledAndBtn::SwitchRedLed(bool bOn) {
  if (bOn) {
    digitalWrite(RED_LED,1);
  }
  else {
    digitalWrite(RED_LED,0);
  }
}


/// @brief
void CledAndBtn::ReedSwitchLeft() {
  //std::cout << "Start Main" << std::endl;
  m_iButtonLeft = digitalRead(SW1_BUTTON);
  m_iSwitchLeft = digitalRead(SW1_SWITCH);
}
/// @brief
void CledAndBtn::ReedSwitchRight() {
  m_iButtonRight = digitalRead(SW2_BUTTON);
  m_iSwitchRight = digitalRead(SW2_SWITCH);
}

/// @brief
void CledAndBtn::ReadIO() {
  try {
    while (m_bLedRunning) {

      ToggleGreenLed();
//      ReedSwitchLeft();
//      ReedSwitchRight();

      // wait
      std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 500 ms warten
    }
  } catch (const std::exception& e) {
    std::cerr << "Exception im Thread: " << e.what() << std::endl;
    m_bLedRunning = false;
  }
}

/// @brief
/// @return
uint16_t CledAndBtn::GetLeftButton() {
  std::unique_lock<std::mutex> lock(mtx);
  m_iButtonLeft = digitalRead(SW1_BUTTON);
  return m_iButtonLeft;
}
/// @brief
/// @return
uint16_t CledAndBtn::GetRightButton() {
  std::unique_lock<std::mutex> lock(mtx);
  m_iButtonRight = digitalRead(SW2_BUTTON);
  return m_iButtonRight;
}
/// @brief
/// @return
uint16_t CledAndBtn::GetLeftSwitch() {
  std::unique_lock<std::mutex> lock(mtx);
  m_iSwitchLeft = digitalRead(SW1_SWITCH);
  return m_iSwitchLeft;
}
/// @brief
/// @return
uint16_t CledAndBtn::GetRightSwitch() {
  std::unique_lock<std::mutex> lock(mtx);
  m_iSwitchRight = digitalRead(SW2_SWITCH);
  return m_iSwitchRight;
}
