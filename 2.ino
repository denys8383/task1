#include <Wire.h>
#include <Adafruit_BMP280.h>

// Створюємо об'єкт для BMP280
Adafruit_BMP280 bmp; 

void setup() {
  Serial.begin(9600);
  Serial.println(F("BMP280 Sensor test"));

  // Ініціалізація датчика (адреса 0x76 або 0x77)
  if (!bmp.begin(0x76)) { 
    Serial.println(F("Не вдалося знайти BMP280! Перевірте з'єднання."));
    while (1);
  }

  /* Налаштування параметрів (необов'язково, але корисно) */
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     
                  Adafruit_BMP280::SAMPLING_X2,     
                  Adafruit_BMP280::SAMPLING_X16,    
                  Adafruit_BMP280::FILTER_X16,      
                  Adafruit_BMP280::STANDBY_MS_500); 
}

void loop() {
  // Зчитування значень
  float temperature = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100.0F; // Перевід у гектопаскалі (hPa)

  Serial.print(F("Температура: "));
  Serial.print(temperature);
  Serial.println(" *C");

  Serial.print(F("Тиск: "));
  Serial.print(pressure);
  Serial.println(" hPa");

  Serial.println("---");
  delay(2000);
}