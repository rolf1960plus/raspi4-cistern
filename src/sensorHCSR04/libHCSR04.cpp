#include <iostream>
#include <string>
#include <wiringPi.h>
#include "libHCSR04.h"
using namespace std;

HCSR04::HCSR04(){}

void HCSR04::test(void) {
  int iHighCount = 0;
  int iLowCount = 0;

  for (int i = 0; i < 100; i ++) {

    delay(10);

    digitalWrite(trigger, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigger, LOW);

    int iHighCount = 0;
    int iLowCount = 0;

    for (int y = 0; y < 1000; y++) {
      if (digitalRead(echo) == HIGH)
        iHighCount++;
      if (digitalRead(echo) == LOW)
        iLowCount++;

      cout << "echo: " << y << " / " << iHighCount << " / " << iLowCount << endl;
    }
  }
}



void HCSR04::init(int trigger, int echo) {
    this->trigger=trigger;
    this->echo=echo;
    pinMode(trigger, OUTPUT);
    pinMode(echo, INPUT);
    digitalWrite(trigger, LOW);
    delay(500);
}

double HCSR04::distance(int timeout) {
    delay(10);

    digitalWrite(trigger, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigger, LOW);

    now=micros();

    while (digitalRead(echo) == LOW && micros()-now<timeout);
        recordPulseLength();

    travelTimeUsec = endTimeUsec - startTimeUsec;
    distanceMeters = 100*((travelTimeUsec/1000000.0)*340.29)/2;

    return distanceMeters;
}

void HCSR04::recordPulseLength() {
    startTimeUsec = micros();
    while ( digitalRead(echo) == HIGH );
    endTimeUsec = micros();
}
