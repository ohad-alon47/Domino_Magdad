#include "PushServo.h"
#include "HeadServo.h"
#include <Arduino.h>
#pragma once
class GunControl{
  public:
    int slot = 0;
    PushServo push;
    HeadServo head;
    GunControl();
    virtual void placeDomino();
};

GunControl::GunControl(){}

// Place a single domino
void GunControl::placeDomino() {
  push.headDown();
  head.skipSlot();
  delay(300);
  push.headUp();
}