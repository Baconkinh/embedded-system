#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_MCP23X17.h>

// กำหนดขนาดของจอ OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// สร้างออบเจ็กต์สำหรับ MCP23017
Adafruit_MCP23X17 mcp;

// === กาหนดพอร์ตของ LED บน MCP23017 ใหม่ ===
#define LED1_PIN 0 // GPA0 (ยังใช้งานปกติ)
// #define LED2_PIN 1 // GPA1 *** พัง! ยกเลิกการใช้งาน ***
#define LED3_PIN 2 // GPA2 *** นำมาใช้งานแทน LED2 ***
#define LED4_PIN 3 // GPA3 *** บังคับปิดตามคำขอ ***

// ตัวแปรสำหรับการจัดการเวลาด้วย millis()
unsigned long previousMillis = 0;
const long interval = 1000; // 1000ms หรือ 1 วินาที

// ตัวแปรเก็บสถานะการทำงาน
bool isToggling = false; 
bool toggleState = false; // false = LED1 ติด/LED3 ดับ, true = LED1 ดับ/LED3 ติด

void setup() {
  // ตั้งค่า UART (Serial)
  Serial.begin(115200);
  
  // ตั้งค่า I2C สำหรับ ESP32 (SDA = 21, SCL = 22 ตามวงจร)
  Wire.begin(21, 22);

  // เริ่มต้นการทำงานจอ OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED allocation failed"));
    for(;;);
  }

  // เริ่มต้นการทำงาน MCP23017 (Address 0x27)
  if (!mcp.begin_I2C(0x27)) {
    Serial.println("Error connecting to MCP23017");
    while (1);
  }

  // === ตั้งค่าโหมดขา I/O ใหม่ ===
  mcp.pinMode(LED1_PIN, OUTPUT);
  mcp.pinMode(LED3_PIN, OUTPUT); // ตั้งค่า LED3 เป็น OUTPUT
  mcp.pinMode(LED4_PIN, OUTPUT); // ตั้งค่า LED4 เป็น OUTPUT เพื่อสั่งปิด

  // === เริ่มต้นปิดไฟทุกดวง (และบังคับปิด LED4 ตลอดไป) ===
  mcp.digitalWrite(LED1_PIN, LOW);
  mcp.digitalWrite(LED3_PIN, LOW); // ปิด LED3
  mcp.digitalWrite(LED4_PIN, LOW); // *** บังคับปิด LED4 ทันทีที่เริ่มทำงาน ***

  // ยกเลิกการกำหนดโหมดขา LED2 (GPA1) เพื่อไม่ให้กระแสไหลผ่านขาที่เสีย

  // เงื่อนไขที่ 1: หน้าจอแสดงข้อความติดค้างไว้ตอนเริ่ม
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ESP32 I2C MCP23017");
  display.println("(Fix: Used LED3)"); // เพิ่มข้อความแจ้งว่าแก้ปัญหาแล้ว
  display.display();
}

// ฟังก์ชันอัปเดตหน้าจอ OLED พร้อมสถานะไฟ (แก้ไขให้แสดง LED3)
void updateOLED(bool led1_status, bool led3_status) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("ESP32 I2C MCP23017");
  display.println("--------------------");
  display.print("LED1 (A0): ");
  display.println(led1_status ? "ON " : "OFF");
  display.print("LED3 (A2): "); // แก้ไขชื่อขาที่แสดง
  display.println(led3_status ? "ON " : "OFF");
  display.println("LED4 (A3): Forced OFF"); // แจ้งสถานะ LED4
  display.display();
}

void loop() {
  // การรับค่าจาก UART Rx
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    if (command == "M0") {
      isToggling = false;
      // พิมพ์หยุดทำงาน ให้ปิดไฟที่กะพริบอยู่ทั้งคู่
      mcp.digitalWrite(LED1_PIN, LOW);
      mcp.digitalWrite(LED3_PIN, LOW);
      updateOLED(false, false);
      Serial.println(">> Stop Toggle");
    } 
    else if (command == "M1") {
      isToggling = true;
      toggleState = false; // เซ็ตสถานะเริ่มต้น: A0 ON, A2 OFF
      
      mcp.digitalWrite(LED1_PIN, HIGH);
      mcp.digitalWrite(LED3_PIN, LOW); // ปิด LED3
      // มั่นใจอีกครั้งว่า LED4 ปิด
      mcp.digitalWrite(LED4_PIN, LOW); 
      
      updateOLED(true, false);
      
      previousMillis = millis();
      Serial.println(">> A0: ON, A2: OFF (LED4 forced OFF)");
    } 
    else if (command.length() > 0) {
      Serial.println(">> Invalid command. Use M0 or M1.");
    }
  }

  // การกะพริบโดยใช้ millis() (แก้ไขให้สลับ LED1 กับ LED3)
  if (isToggling) {
    unsigned long currentMillis = millis();
    
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      toggleState = !toggleState;
      
      if (toggleState == false) {
        // จังหวะที่ 1: LED1 ติด, LED3 ดับ
        mcp.digitalWrite(LED1_PIN, HIGH);
        mcp.digitalWrite(LED3_PIN, LOW);
        updateOLED(true, false);
      } else {
        // จังหวะที่ 2: LED1 ดับ, LED3 ติด
        mcp.digitalWrite(LED1_PIN, LOW);
        mcp.digitalWrite(LED3_PIN, HIGH);
        updateOLED(false, true);
      }
      // ในลูปกะพริบ ไม่จำเป็นต้องสั่งปิด LED4 ซ้ำ เพราะเราสั่งปิดไปแล้วใน Setup และ M1 และไม่มีโค้ดส่วนไหนสั่งเปิดมัน
    }
  }
}