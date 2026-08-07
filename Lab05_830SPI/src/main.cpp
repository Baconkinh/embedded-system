#include <Arduino.h>
#include <SPI.h>
#define PIN_SCLK 18
#define PIN_MISO 19
#define PIN_MOSI 23
#define PIN_CS   14
 
const uint16_t ADS1118_CONFIG = 0xC38B;
const float ADS1118_FSR = 4.096;
SPISettings spiSettings(1000000, MSBFIRST, SPI_MODE1);
 
float readADS1118_AIN0()
{
    SPI.beginTransaction(spiSettings);
    digitalWrite(PIN_CS, LOW);
    SPI.transfer(ADS1118_CONFIG >> 8);
    SPI.transfer(ADS1118_CONFIG & 0xFF);
    digitalWrite(PIN_CS, HIGH);
    SPI.endTransaction();
    delay(9);  
    SPI.beginTransaction(spiSettings);
    digitalWrite(PIN_CS, LOW);
    uint8_t dataMSB = SPI.transfer(0x00);
    uint8_t dataLSB = SPI.transfer(0x00);
    digitalWrite(PIN_CS, HIGH);
    SPI.endTransaction();
    int16_t adcValue = (dataMSB << 8) | dataLSB;
    return adcValue * ADS1118_FSR / 32768.0;
}
 
void setup()
{
    delay(1000);
    Serial.begin(115200);
    pinMode(PIN_CS, OUTPUT);
    digitalWrite(PIN_CS, HIGH);
    SPI.begin(PIN_SCLK, PIN_MISO, PIN_MOSI, PIN_CS);
    Serial.println("ADS1118 AIN0");
}
 
void loop()
{
    float voltage = readADS1118_AIN0();
    Serial.print("Voltage = ");
    Serial.print(voltage, 4);
    Serial.println(" V");
    delay(500);
}