#include <Servo.h>
#include <Arduino.h>
#pragma once
class HeadServo{
  private:
    const int SERVO_HEAD_PIN = 12;//red - middle row, brown - bottom row
    const int HEAD_SECONDS_FOR_SLOT = 375;
    const int HEAD_SPEED_FOR_MOVE = 0;
    const int HEAD_SPEED_FOR_STOP = 90;

  public:
    Servo servoHead;
    int slotNum;
    HeadServo();
    void skipSlot();
    void goToZero();
};

HeadServo::HeadServo(){
  servoHead.attach(SERVO_HEAD_PIN);
  slotNum = 1;
}

void HeadServo::skipSlot(){
  servoHead.write(HEAD_SPEED_FOR_MOVE);
  delay(HEAD_SECONDS_FOR_SLOT);
  servoHead.write(HEAD_SPEED_FOR_STOP);
  slotNum = slotNum + 1;
  if (slotNum == 20){
    goToZero();
  }
}

void HeadServo::goToZero(){
  servoHead.write(-HEAD_SPEED_FOR_MOVE);
  delay(HEAD_SECONDS_FOR_SLOT*20);
  servoHead.write(HEAD_SPEED_FOR_STOP);
}