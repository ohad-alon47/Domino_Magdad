#include <Servo.h>
#include <Arduino.h>
#pragma once
class PushServo{
  private:
    const int SERVO_PUSH_PIN = 11;
    const int PUSH_DEGREE_FOR_DROP = 120;
    const int PUSH_DEGREE_FOR_UP = 0;

  public:
    Servo servoPush;
    PushServo();
    void headDown();
    void headUp();
};

PushServo::PushServo(){
  servoPush.attach(SERVO_PUSH_PIN);
}

void PushServo::headDown(){
  servoPush.write(PUSH_DEGREE_FOR_DROP);
}

void PushServo::headUp(){
  servoPush.write(PUSH_DEGREE_FOR_UP);
}