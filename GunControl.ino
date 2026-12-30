class GunControl{
  pubic:
    int slot;
    PushServo push;
    HeadServo head;
    GunControl();
}

GunControl::GunControl(){
  slot = 0;
  push = PushServo();
  head = HeadServo();
}

// Place a single domino
void placeDomino(int x, int y) {
  moveTo(x,y);
  push.headDown();
  head.skipSlot();
  delay(300);
  head.headUp();
}