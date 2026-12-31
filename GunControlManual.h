#include "GunControl.h"
#pragma once
class GunControlManual : public GunControl {
    private:
    const int SPEED = 10;
    const int HEAD_SPEED_FOR_STOP = 90;
    const int HEAD_SPEED_FOR_MOVE = HEAD_SPEED_FOR_STOP + SPEED;

    public:
    GunControlManual();
    void placeDomino() override;
};

// Place a single manually
void GunControlManual::placeDomino() {
  push.headDown();
  head.setSpeed(HEAD_SPEED_FOR_MOVE);
  String line = String(Serial.readStringUntil('\n'));
  if (line == "STOP") {
    head.stop();
  }
  delay(500);
  push.headUp();
  delay(500);
}