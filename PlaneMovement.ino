class PlaneMovement{
  public:
    float place_in_x = 0;
    float place_in_y = 0;
    StepperX stepX;
    StepperY stepY;
    PlaneMovement();

}

PlaneMovement::PlaneMovement(){
  stepX = StepperrX();
  stepY = StepperY();
}

void moveTo(int x = -1, int y = -1) {
  if (x>=0){
    stepX.moveX(x);
    place_in_x = x;
  }
  if (y>=0){
    stepY.moveY(y)
    place_in_y = y;
  }
  activateMotion();
}

void activateMotion() {
  while ((!stepX.motionComplete()) || (!stepY.motionComplete())) {
    stepX.processMovement();
    stepY.processMovement();
  }
}