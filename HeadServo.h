#include <Servo.h>
#include <Arduino.h>
#pragma once
class HeadServo{
  private:
  const int SLOTS = 20;
  const int SERVO_HEAD_PIN = 12;//red - middle row, brown - bottom row
  const int HEAD_SECONDS_FOR_SLOT = 375;
  const int SPEED = 10;
  const int HEAD_SPEED_FOR_STOP = 90;
  const int HEAD_SPEED_FOR_MOVE = HEAD_SPEED_FOR_STOP + SPEED;
  const int HEAD_SPEED_BACKWARDS = HEAD_SPEED_FOR_STOP - SPEED;

  public:
  Servo servoHead;
  int slotNum;
  HeadServo();
  void skipSlot();
  void wiggle();
  void setSpeed();
  void stop();
  void goToZero();
};

HeadServo::HeadServo(){
  servoHead.attach(SERVO_HEAD_PIN);
  slotNum = 0;
}

void HeadServo::wiggle(){
  servoHead.write(HEAD_SPEED_FOR_STOP + SPEED);
  delay(HEAD_SECONDS_FOR_SLOT / 3);
  servoHead.write(HEAD_SPEED_FOR_STOP - SPEED);
  delay(2 * HEAD_SECONDS_FOR_SLOT / 3);
  servoHead.write(HEAD_SPEED_FOR_STOP + SPEED);
  delay(HEAD_SECONDS_FOR_SLOT / 3);
}

void HeadServo::setSpeed(int speed){
  servoHead.write(speed);
}

void HeadServo::skipSlot(){
  servoHead.write(HEAD_SPEED_FOR_MOVE);
  delay(HEAD_SECONDS_FOR_SLOT);
  servoHead.write(HEAD_SPEED_FOR_STOP);
  wiggle();
  if (++slotNum == SLOTS){
    goToZero();
  }
}

void HeadServo::stop(){
  servoHead.write(HEAD_SPEED_FOR_STOP);
}

void HeadServo::goToZero(){
  servoHead.write(180-HEAD_SPEED_FOR_MOVE);
  delay(HEAD_SECONDS_FOR_SLOT*20);
  servoHead.write(HEAD_SPEED_FOR_STOP);
}