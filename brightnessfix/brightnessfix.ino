const int ledPin = 9;

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // Разные уровни яркости
  analogWrite(ledPin, 0);     // Выключено
  delay(1000);
  
  analogWrite(ledPin, 64);    // 25% яркости
  delay(1000);
  
  analogWrite(ledPin, 128);   // 50% яркости
  delay(1000);
  
  analogWrite(ledPin, 192);   // 75% яркости
  delay(1000);
  
  analogWrite(ledPin, 255);   // 100% яркости
  delay(1000);
}