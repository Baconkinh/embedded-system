#include <Arduino.h>
 
#define LED1 5
#define LED2 26
#define LED3 27
#define SW1 26
 
hw_timer_t * timer0 = NULL;

void IRAM_ATTR isr_Timer() {
    
    digitalWrite(LED1,!digitalRead(LED1));
    digitalWrite(LED2, !digitalRead(LED2));
    digitalWrite(LED3, !digitalRead(LED3));
}

void setup() {
    delay(1000);
    Serial.begin(115200);
    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);
    pinMode(LED3, OUTPUT);

    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);    
    digitalWrite(LED3, HIGH);

    timer0=timerBegin(0, 80, true);
    timerAttachInterrupt(timer0, &isr_Timer, true);
    timerAlarmEnable(timer0);

}
 
void loop() {
  
 
}