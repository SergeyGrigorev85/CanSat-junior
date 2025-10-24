const int buttonPin = 2;     // Пин кнопки
const int ledPin = 13;       // Пин светодиода (встроенный)
int buttonState = 0;         // Переменная для состояния кнопки

void setup() {
  pinMode(buttonPin, INPUT); // Кнопка как вход
  pinMode(ledPin, OUTPUT);   // Светодиод как выход
  Serial.begin(9600);        // Инициализация Serial
}

void loop() {
  // Чтение состояния кнопки
  buttonState = digitalRead(buttonPin);
  
  // Если кнопка нажата
  if (buttonState == HIGH) {
    digitalWrite(ledPin, HIGH);  // Включить светодиод
    Serial.println("Кнопка нажата!");
  } else {
    digitalWrite(ledPin, LOW);   // Выключить светодиод
  }
  
  delay(100); // Небольшая задержка
}