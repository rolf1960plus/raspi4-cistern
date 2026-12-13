#ifndef __LEDANDBTNS_H__
#define __LEDANDBTNS_H__

#include <vector>
#include <mutex>
#include <numeric> // Für std::accumulate

// Taster/Schalter
#define SW1_BUTTON  22   // GPIO.22
#define SW1_SWITCH  21   // GPIO.21

#define SW2_BUTTON  26   // GPIO.26
#define SW2_SWITCH   1   // GPIO.1

// LED
#define GREEN_LED    7   // GPIO.7
#define RED_LED      3   // GPIO.3

class CledAndBtn {
  public:
    CledAndBtn();
    ~CledAndBtn();
    void SwitchRedLed(bool bOn);

    uint16_t GetLeftButton();
    uint16_t GetRightButton();
    uint16_t GetLeftSwitch();
    uint16_t GetRightSwitch();

  private:
    void ReadIO();
    void ToggleGreenLed();
    void ReedSwitchLeft();
    void ReedSwitchRight();

    uint16_t m_iButtonLeft;
    uint16_t m_iSwitchLeft;
    uint16_t m_iButtonRight;
    uint16_t m_iSwitchRight;

    uint16_t m_iTimerToggle;

    // Thread
    std::mutex mtx;
    std::atomic<bool> m_bLedRunning;
    std::thread TimerThread;
};

#endif
