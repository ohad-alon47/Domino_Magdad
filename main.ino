GunControle gun = GunControl();
PlaneMovement xy = PlaneMovement();

void readLine(){
  if (Serial.available() > 0) {
    String line = Serial.readStringUntil('\n');
    line.trim(); 
    return line;
  }
  return "";
}

void loopAction(){
  int x;
  int y;
  String line = String(Serial.readStringUntil('\n'));
  if (line != ""){
    int commaIndex = line.indexOf(',');
    if (commaIndex > 0) {
      String part1 = line.substring(0, commaIndex);
      String part2 = line.substring(commaIndex + 1);
      part1.trim();
      part2.trim();
      x = part1.toInt();
      y = part2.toInt();
    }
    gun.placeDomino(x,y);
  }
}

void drawLine(int len) {
  for(int i = 0; i < len; i++) {
    String line = String(Serial.readStringUntil('\n'));
    if (line != ""){
      placeDomino(i,0);
    }
  }
}


void loop() {
//  loopAction();
  const int LINE_LEN = 10;
  drawLine(LINE_LEN);
}