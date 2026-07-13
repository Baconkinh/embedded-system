#include <Arduino.h>
 
#define LED1 2
#define LED2 16
#define LED3 17
#define SW1 26
 
hw_timer_t *timer0;
bool flag_isr = false;
uint8_t count_led2 = 0;
uint64_t press_time = 0;
uint16_t count_exit=0;

bool last_sw_state = HIGH;
uint64_t last_debounce_time = 0;
const uint64_t debounce_delay = 50;

void IRAM_ATTR isr_timer(void){
    flag_isr = true;
}
 
void IRAM_ATTR isr_externalinterapt(void){
  if(digitalRead(SW1)==LOW){
    digitalWrite(LED3,!digitalRead(LED3));
    count_exit++;
    Serial.println(count_exit);

  }
}
 
void setup() {
  Serial.begin(115200);
 
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(SW1, INPUT_PULLUP);
 
  digitalWrite(LED1, LOW);
  digitalWrite(LED2, LOW);
  digitalWrite(LED3, LOW);
 

  //config time interrupt
  timer0 = timerBegin(0, 80, true);
  timerAttachInterrupt(timer0, &isr_timer, true);
  timerAlarmWrite(timer0, 500000, true);        
  timerAlarmEnable(timer0);


  //config extranla interrrupt
  //attachInterrupt(digitalPinToInterrupt(SW1),&isr_externalinterapt,CHANGE);

}
 
void loop() {
    if(flag_isr == true){
        flag_isr = false;
        
        // LED1 กระพริบตลอดเวลาทุกๆ 0.5 วินาทีเหมือนเดิม
        digitalWrite(LED1, !digitalRead(LED1));
        Serial.println("LED1");
 
        count_led2++; // เพิ่มค่าทีละ 1 ทุกๆ 0.5 วินาที

        if(count_led2 <= 10){
            // จังหวะที่ 1-5 (): ให้ LED2 ดับๆ ติดๆ สลับสถานะ
            digitalWrite(LED2, !digitalRead(LED2));
            Serial.println("LED2 Working");
        } 
        else if(count_led2 > 10 && count_led2 <= 11){
            // จังหวะที่ 10-16 (รวม 6 จังหวะ = 3 วินาที): บังคับให้ LED2 ดับสนิท
            digitalWrite(LED2, LOW);
            Serial.println("LED2 OFF (5 Seconds Sleep)");
        } 
        else {
            // เมื่อครบ 6 จังหวะ (เกิน 3 วินาทีแล้ว) ให้รีเซ็ตกลับไปเริ่มนับ 1 ใหม่ในรอบหน้า
            count_led2 = 0; 
        }
    }
 

  /*  
  
  if(status_sw1==LOW){
        //delay(200);
        status_sw1 = digitalRead(SW1);
        if(status_sw1==LOW){
            digitalWrite(LED3, !digitalRead(LED3));
        }
    }
  
  */ 
/*
*/
 // 1. อ่านค่าปัจจุบันจากปุ่มกด
  bool reading = digitalRead(SW1);

  // 2. เช็คว่าปุ่มมีการเปลี่ยนแปลงไหม (ไม่ว่าจะกดลงหรือปล่อยขึ้น)
  if (reading != last_sw_state) {
      last_debounce_time = millis(); // รีเซ็ตจับเวลาใหม่ทุกครั้งที่สัญญาณขยับ
  }

  // 3. ปล่อยให้เวลาผ่านไปจนนิ่ง (เกิน 50ms)
  if ((millis() - last_debounce_time) > debounce_delay) {
      
      // เช็คว่าสถานะที่นิ่งแล้วนั้น เปลี่ยนไปจากสถานะจริงรอบก่อนหรือไม่
      // (ตัวแปร button_state เอาไว้จำสถานะสุดท้ายที่เสถียรแล้วจริงๆ)
      static bool button_state = HIGH; 
      
      if (reading != button_state) {
          button_state = reading; // อัปเดตสถานะที่เสถียรปัจจุบัน

          // ถ้าสถานะที่เสถียรนั้นเป็น LOW แปลว่า "เพิ่งกดปุ่มลงไปจริง"
          if (button_state == LOW) {
              digitalWrite(LED3, !digitalRead(LED3)); // สลับสถานะ LED3
              Serial.println("SW1 Pressed -> LED3 Toggle!");
          }
      }
  }

  // 4. บันทึกค่าที่อ่านได้รอบนี้ ไว้เช็คการขยับในรอบหน้า
  last_sw_state = reading;

}