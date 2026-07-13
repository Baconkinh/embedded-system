#include <Arduino.h>


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  delay(100);
  Serial.println("Start !");
  pinMode(5,OUTPUT);
  pinMode(25,INPUT_PULLUP);
  digitalWrite(5,HIGH); //OFF LED

  //digi2
  pinMode(16,OUTPUT);
  pinMode(26,INPUT_PULLUP);
  digitalWrite(16,HIGH); //OFF LED
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(25)==LOW){
    digitalWrite(5,LOW);
  
  }else{
    digitalWrite(5,HIGH);
    
  }
  if(digitalRead(26)==HIGH){
    digitalWrite(16,LOW);
  
  }else{
    digitalWrite(16,HIGH);
  }
}

