#include "PlaneMovement.h"
#include "GunControl.h"

GunControl gun;
PlaneMovement xy;

void putDomino(int x,int y){
  xy.moveTo(x,y);
  gun.placeDomino();
}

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
  if (line != "" and line != "done" and line != "done\n"){
    int commaIndex = line.indexOf(',');
    if (commaIndex > 0) {
      String part1 = line.substring(0, commaIndex);
      String part2 = line.substring(commaIndex + 1);
      part1.trim();
      part2.trim();
      x = part1.toInt();      
      y = part2.toInt();
      xy.moveTo(x,y);
    }
  }
}

void setup(){
  Serial.begin(115200);
}

void loop() {
  loopAction();
  Serial.write("done\n")
  }