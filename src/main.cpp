#include <BFED.h>
BFED* BUF; 

void setup() {
  Serial.begin(115200);
  //Serial.setRxBufferSize(1024);
  Serial2.begin(115200);
  BUF = BFED::GetInstance();
}

void loop() {
  if(Serial2.available() > 0){
    BUF->GetSetting();
    BUF->SendMessage();
  }
  delay(1000);
  Serial.println("loop");
}