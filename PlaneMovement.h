#include "StepperX.h"
#include "StepperY.h"
#include <Arduino.h>
#pragma once
class PlaneMovement{
  public:
    float place_in_x = 0;
    float place_in_y = 0;
    StepperX stepX;
    StepperY stepY;
    PlaneMovement();
    void moveTo(int x, int y);
    void activateMotion();
};

PlaneMovement::PlaneMovement(){}

void PlaneMovement::moveTo(int x = -1, int y = -1) {
  if (x>=0){
    stepX.moveX(x);
    place_in_x = x;
  }
  if (y>=0){
    stepY.moveY(y);
    place_in_y = y;
  }
  activateMotion();
}

void PlaneMovement::activateMotion() {
  while ((!stepX.motionComplete()) || (!stepY.motionComplete())) {
    stepX.processMovement();
    stepY.processMovement();
  }
}