#include <OneWire.h>
#include <DallasTemperature.h>

// Номер піна, до якого підключені датчики
#define ONE_WIRE_BUS 4

// Налаштування OneWire для зв'язку з пристроями
OneWire oneWire(ONE_WIRE_BUS);

// Передаємо OneWire бібліотеці DallasTemperature
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(115200);
  Serial.println("1-Wire DS18B20 Test");

  // Старт бібліотеки
  sensors.begin();

  // Перевірка кількості знайдених датчиків
  int count = sensors.getDeviceCount();
  Serial.print("Знайдено датчиків: ");
  Serial.println(count);
}

void loop() {
  // Команда всім датчикам на шині виміряти температуру
  Serial.print("Зчитування температур... ");
  sensors.requestTemperatures(); 
  Serial.println("Готово.");

  // Вивід температури для кожного з 3-х датчиків за індексом
  for (int i = 0; i < sensors.getDeviceCount(); i++) {
    float tempC = sensors.getTempCByIndex(i);
    
    Serial.print("Датчик ");
    Serial.print(i + 1);
    Serial.print(": ");
    
    if (tempC != DEVICE_DISCONNECTED_C) {
      Serial.print(tempC);
      Serial.println(" *C");
    } else {
      Serial.println("Помилка: датчик відключено");
    }
  }

  Serial.println("-----------------------");
  delay(3000);
}