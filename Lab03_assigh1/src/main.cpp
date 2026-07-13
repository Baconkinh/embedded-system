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
int64_t lasttime20ms = 0;
bool flag_extii = false;
bool last =false;

void IRAM_ATTR isr_timer(void){
    flag_isr = true;
}
 
void IRAM_ATTR isr_externalinterapt(void){
  flag_extii=true;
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
  attachInterrupt(digitalPinToInterrupt(SW1),&isr_externalinterapt,CHANGE);

}
 
void loop() {
    if(flag_isr == true){
        flag_isr = false;
        
        // LED1 กระพริบตลอดเวลาทุกๆ 0.5 วินาทีเหมือนเดิม
        digitalWrite(LED1, !digitalRead(LED1));
        Serial.println("LED1");
 
        count_led2++; // เพิ่มค่าทีละ 1 ทุกๆ 0.5 วินาที

        if(count_led2 <= 10){
            // จังหวะที่ 1-5 (รวม 2.5 วินาที): ให้ LED2 ดับๆ ติดๆ สลับสถานะ
            digitalWrite(LED2, !digitalRead(LED2));
            Serial.println("LED2 Working");
        } 
        else if(count_led2 > 10 && count_led2 <= 16){
            // จังหวะที่ 6-12 (รวม 6 จังหวะ = 3 วินาที): บังคับให้ LED2 ดับสนิท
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
  /*bool current_sw_state = digitalRead(SW1);

    // ตรวจสอบว่าสถานะปุ่มเปลี่ยนไปจากรอบก่อนหน้าหรือไม่ (เกิดการกด หรือ สัญญาณรบกวน Bounce)
    if (current_sw_state != last_sw_state) {
        last_debounce_time = millis(); // บันทึกเวลาที่มีการเปลี่ยนแปลงล่าสุด
    }

    // ถ้าสัญญาณนิ่งพอนานกว่าค่า debounce_delay (50ms) แสดงว่าเป็นสัญญาณกดจริง ไม่ใช่ Bounce
    if ((millis() - last_debounce_time) > debounce_delay) {
        // เช็คว่าปุ่มถูกกดลงจริงๆ (LOW) ณ จังหวะนั้น
        if (current_sw_state == LOW && last_sw_state == HIGH) {
            digitalWrite(LED3, !digitalRead(LED3)); // สลับสถานะ LED3
            Serial.println("SW1 Pressed -> LED3 Toggle!");
        }
    }

    // บันทึกสถานะปัจจุบันไว้เปรียบเทียบในลูปถัดไป
    last_sw_state = current_sw_state;*/

    if (flag_extii==true)
    {
        flag_extii=false;
        press_time=millis();
        last=true;
        
    }
    
    if (last=true)

    {
        last=false;
        if(press_time-millis()<=20){
            digitalWrite(LED3, !digitalRead(LED3));
        }
    }
    


}