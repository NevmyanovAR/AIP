/**
 * @file sketch.ino
 * @brief Удаление цифр из строки, введенной пользователем.
 *
 * Программа считывает строку с последовательного порта,
 * удаляет из нее все цифры и выводит результат.
 * Используется двухуказательный подход для эффективной фильтрации.
 */

#include <Arduino.h>
#include <ctype.h>
#include "utils_arduino.h"

const int MAX_BUFFER = 64; ///< Максимальный размер буфера для строки

/**
 * @brief Инициализация и выполнение основной логики программы.
 *
 * Настройка последовательного порта, ввод строки,
 * удаление цифр и вывод результата.
 */
void setup() {
  Serial.begin(9600); // Инициализация последовательного порта

  // Ожидание подключения Serial (актуально для некоторых плат, например,
  // Leonardo)
  while (!Serial);

  printTitle(3, 4, 1);

  char str[MAX_LENGTH] = ""; ///< Буфер для хранения введенной строки

  inputVar("Enter one string", str, MAX_LENGTH);

  printAnswer("Original string", str, 25);

  int originalLength = strlen(str);
  printAnswer("Original length", originalLength, 25, 3, false);

  // Двухуказательный подход: фильтрация без цифр
  int newLength = 0; ///< Индекс для записи символов без цифр
  for (int i = 0; str[i] != '\0'; i++) {
    if (!isdigit(str[i])) { // Проверка: не является ли символ цифрой
      str[newLength++] = str[i]; // Копируем только нецифровые символы
    }
  }
  str[newLength] = '\0'; // Завершаем строку нулем

  // Вывод результата
  if (newLength == 0) {
    printAnswer("String is empty!");
  } else if (originalLength == newLength) {
    printAnswer("String was not changed!");
  } else {
    printAnswer("Changed string", str, 25);
    printAnswer("New length", newLength, 25, 3, false);
  }
}

/**
 * @brief Бесконечный цикл (не используется).
 *
 * В данной программе основная логика выполняется единожды в setup().
 */
void loop() {
  // Ничего не делаем
}