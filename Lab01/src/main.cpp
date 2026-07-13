#include <Arduino.h>


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  delay(100);
  Serial.println("Start !");
  pinMode(5,OUTPUT);
  pinMode(25,INPUT);
  digitalWrite(5,HIGH); //OFF LED
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(25)==LOW){

    
    digitalWrite(5,LOW);
 
  }else{
    digitalWrite(5,HIGH);
  }
  
}

