#include <SpeedyStepper.h>

class StepperY{
  private:
    const int STEP_PIN = 54;//X
    const int DIR_PIN = 55;
    const int ENABLE_PIN = 38;
    const float STEPS_PER_UNIT = 333;
  
  public:
    int place_in_y;
    SpeedyStepper stepper;
    StepperY();
    void moveY(int steps);
    void processMovement();
    void zero();
    void motionComplete();
};

StepperY::StepperY(){
  pinMode(ENABLE_PIN, OUTPUT);
  digitalWrite(ENABLE_PIN, LOW);
  stepper.connectToPins(STEP_PIN, DIR_PIN);
  stepper.setAccelerationInStepsPerSecondPerSecond(800);
  stepper.setSpeedInStepsPerSecond(400);
}

void StepperY::processMovement(){
  stepper.processMovement();
}

void StepperY::moveY(int steps){
  stepper.setupRelativeMoveInSteps(steps*STEPS_PER_UNIT);
  place_in_y = place_in_y + steps;
}

void StepperY::zero(){
  moveY(-place_in_y);
}

void StepperY::motionComplete(){
  stepper.motionComplete();
}

bool StepperY::motionComplete(){
  return stepper.motionComplete();
}