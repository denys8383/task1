// Визначення пінів згідно з завданням
const int photoPin = 34; // Пін для АЦП (фоторезистор) 
const int ledPin = 25;   // Пін для ЦАП (DAC1 - світлодіод) 

void setup() {
  Serial.begin(115200);
  pinMode(photoPin, INPUT);
}

void loop() {
  // 1. Отримання значення від фоторезистора (0 - 4095) [cite: 19]
  int rawValue = analogRead(photoPin); 
  
  // 2. Конвертація значення АЦП (12 біт) у значення ЦАП (8 біт: 0-255) [cite: 21]
  // Чим темніше (менше число rawValue), тим яскравіше горить світлодіод
  int dacValue = map(rawValue, 0, 4095, 255, 0); 

  // 3. Зміна значення ЦАП [cite: 22]
  dacWrite(ledPin, dacValue); 

  // Вивід даних для звіту (потрібно зафіксувати 5 різних значень) 
  Serial.print("ADC Raw: ");
  Serial.print(rawValue);
  Serial.print(" | DAC Output: ");
  Serial.println(dacValue);

  delay(500); // Затримка для стабільності зчитування
}