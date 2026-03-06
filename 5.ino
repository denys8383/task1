#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// Налаштування пінів
#define ONE_WIRE_BUS 4
#define LIGHT_SENSOR_PIN 34 

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);
Adafruit_BMP280 bmp; // I2C

void setup() {
  Serial.begin(115200);
  
  // Ініціалізація DS18B20
  ds18b20.begin();
  
  // Ініціалізація BMP280
  if (!bmp.begin(0x76)) { // Адреса може бути 0x76 або 0x77
    Serial.println("Помилка: BMP280 не знайдено!");
  }

  Serial.println("Система готова до роботи");
}

void loop() {
  // 1. Зчитування DS18B20
  ds18b20.requestTemperatures();
  float tempDS = ds18b20.getTempCByIndex(0);

  // 2. Зчитування BMP280
  float tempBMP = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100.0F; // в гПа

  // 3. Зчитування Фоторезистора
  int lightRaw = analogRead(LIGHT_SENSOR_PIN);

  // Вивід у консоль
  Serial.println("--- Дані з датчиків ---");
  Serial.print("DS18B20 Температура: "); Serial.print(tempDS); Serial.println(" *C");
  Serial.print("BMP280 Температура: "); Serial.print(tempBMP); Serial.println(" *C");
  Serial.print("BMP280 Тиск: "); Serial.print(pressure); Serial.println(" hPa");
  Serial.print("Освітленість (raw): "); Serial.println(lightRaw);
  
  Serial.println("-----------------------");
  delay(2000);
}