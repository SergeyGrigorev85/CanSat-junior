void setup() {
  Serial.begin(9600);
  Serial.println("Введите текст:");
}

void loop() {
  // Проверяем, есть ли данные для чтения
  if (Serial.available() > 0) {
    // Читаем введенную строку
    String input = Serial.readString();
    input.trim(); // Убираем пробелы и переносы строк
    
    // Выводим то, что ввел пользователь
    Serial.print("Вы ввели: ");
    Serial.println(input);
    
    // Ждем следующий ввод
    Serial.println("Введите следующий текст:");
  }
}