// Управление яркостью светодиода с помощью ШИМ

const int ledPin = 9;    // Пин для светодиода (должен поддерживать ШИМ: 3, 5, 6, 9, 10, 11)

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);    // Инициализация последовательного порта
  Serial.println("ШИМ управление светодиодом");
  Serial.println("Яркость изменяется от 0 до 255");
}

void loop() {
  // Плавное увеличение яркости
  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(ledPin, brightness);  // Установка яркости (0-255)
    delay(10);                        // Задержка для плавности
  }
  
  // Плавное уменьшение яркости
  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(ledPin, brightness);  // Установка яркости (0-255)
    delay(10);                        // Задержка для плавности
  }
  
  delay(1000);  // Пауза между циклами
}