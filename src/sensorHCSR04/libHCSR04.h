#ifndef __HCSR04_H__
#define __HCSR04_H__

// ULTRASCHALL
// wiringpi
#define GPIO_TRIGGER     27    // GPIO.27
#define GPIO_ECHO         0    // GPIO.0

class HCSR04 {
  public:
    HCSR04();
    ~HCSR04();
    void DistanceMeasurement();
    double GetDistanceInm(void);

  private:
    volatile long m_lStartTimeUsec;
    volatile long m_lEndTimeUsec;
    double m_idDistanceMeters;
    long m_lTravelTimeUsec;
    long now;
    int m_iTimeOut;

    int m_iTrigger;
    int m_iEcho;


    void recordPulseLength();
    std::atomic<bool> running;
    std::thread MeasureThread;

};

#endif
