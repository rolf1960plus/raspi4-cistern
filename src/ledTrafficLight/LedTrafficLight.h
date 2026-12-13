#ifndef __LEDTRAFFICLIGHT__
#define __LEDTRAFFICLIGHT__

class LedTrafficLight {
  public:
    LedTrafficLight(int iGreen, int iRed, int iYellow);
    ~LedTrafficLight();
    void Init();
    void Green();
    void Red();
    void Yellow();


  protected:

  private:
    int iGPIOLedGreen;
    int iGPIOLedRed;
    int iGPIOLedYellow;

};
#endif  // __LEDTRAFFICLIGHT__
