
//------------------------------------------------------------------------
// GitHub Repo
// (c) by GrSoft
//------------------------------------------------------------------------
/// Revision: 0.1
/// Date:     2024/12/20
/// Author:   GRIMM Rolf
/// Funktion: Treiber für AMPEL Leds
//------------------------------------------------------------------------
#include "wiringPi.h"
#include "LedTrafficLight.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>


LedTrafficLight::LedTrafficLight(int iGreen, int iRed, int iYellow) {
  iGPIOLedGreen  = iGreen;
  iGPIOLedRed    = iRed;
  iGPIOLedYellow = iYellow;

}

void LedTrafficLight::Init() {
  pinMode(iGPIOLedGreen, OUTPUT);
  pinMode(iGPIOLedRed, OUTPUT);
  pinMode(iGPIOLedYellow, OUTPUT);
  digitalWrite(iGPIOLedGreen, LOW);
  digitalWrite(iGPIOLedRed, LOW);
  digitalWrite(iGPIOLedYellow, LOW);
}
void LedTrafficLight::Green() {
  digitalWrite(iGPIOLedGreen, HIGH);
  digitalWrite(iGPIOLedRed, LOW);
  digitalWrite(iGPIOLedYellow, LOW);
};
void LedTrafficLight::Red() {
  digitalWrite(iGPIOLedGreen, LOW);
  digitalWrite(iGPIOLedRed, HIGH);
  digitalWrite(iGPIOLedYellow, LOW);
};
void LedTrafficLight::Yellow() {
  digitalWrite(iGPIOLedGreen, LOW);
  digitalWrite(iGPIOLedRed, LOW);
  digitalWrite(iGPIOLedYellow, HIGH);
};


LedTrafficLight::~LedTrafficLight() {
}

// END
