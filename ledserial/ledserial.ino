#define led 9

void setup() {
  pinMode(led, OUTPUT);    // Настройка встроенного светодиода
  Serial.begin(9600);              // Запуск Serial-порта
}

void loop() {
  if (Serial.available() > 0) {    // Если есть данные в Serial
    char command = Serial.read();  // Читаем команду
    
    if (command == '1') {          // Если получили '1'
      digitalWrite(led, HIGH); // Включить светодиод
      Serial.println("LED ON");    // Отправить подтверждение
    }
    else if (command == '0') {     // Если получили '0'
      digitalWrite(led, LOW);  // Выключить светодиод
      Serial.println("LED OFF");   // Отправить подтверждение
    }
  }
}