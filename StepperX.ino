#include <SpeedyStepper.h>

class StepperX{
  private:
    const int STEP_PIN = 26;//E0
    const int DIR_PIN = 28;
    const int ENABLE_PIN = 24;
    const float STEPS_PER_UNIT = 333;

  public:
    int place_in_x;
    SpeedyStepper stepper;
    StepperX();
    void moveX(int steps);
    void processMovement();
    void zero();
    void motionComplete();
    bool motionComplete();
};

StepperX::StepperX(){
  pinMode(ENABLE_PIN, OUTPUT);
  digitalWrite(ENABLE_PIN, LOW);
  stepper.connectToPins(STEP_PIN, DIR_PIN);
  stepper.setAccelerationInStepsPerSecondPerSecond(8000);
  stepper.setSpeedInStepsPerSecond(4000);
}

void StepperX::processMovement(){
  stepper.processMovement();
}

void StepperX::moveX(int steps){
  stepper.setupRelativeMoveInSteps(steps*STEPS_PER_UNIT);
  place_in_x = place_in_x + steps;
}

void StepperX::zero(){
  moveX(-place_in_x);
}

void StepperX::motionComplete(){
  stepper.motionComplete();
}

bool StepperX::motionComplete(){
  return stepper.motionComplete();
}