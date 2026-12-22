#include <Wire.h>
static volatile int latest=-1;
void gotBytes(int n){
  if(n==2 && Wire.read()==0x41)latest=Wire.read();
  while(Wire.available())Wire.read();
}
void setup(){
  Serial.begin(115200);
  Wire.onReceive(gotBytes);
  if(!Wire.begin((uint8_t)0x42,21,22,100000))Serial.println("I2C start failed");
}
void loop(){
  static int last=-1;
  int v=latest;
  if(v!=last){Serial.println(v);last=v;}
  delay(10);
}
