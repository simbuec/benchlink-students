void setup(){
  Serial.begin(115200);
  Serial2.begin(9600,SERIAL_8N1,16,17);
}
void loop(){
  if(Serial2.available()){
    int b=Serial2.read();
    if(b>=0){Serial2.write((uint8_t)b);Serial.println(b);}
  }
}
