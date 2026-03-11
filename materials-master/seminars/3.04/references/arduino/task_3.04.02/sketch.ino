/**
 * @file sketch.ino
 * @brief Сортировка заглавных латинских букв в строке по возрастанию.
 *
 * Программа считывает строку с последовательного порта,
 * сортирует только заглавные буквы (A-Z), не затрагивая остальные символы,
 * и выводит результат. Используется пузырьковый метод с флагом сортировки.
 */

#include <Arduino.h>
#include <ctype.h>
#include "utils_arduino.h"

const int MAX_BUFFER = 64; ///< Максимальный размер буфера для строки

/**
 * @brief Инициализация и выполнение основной логики программы.
 *
 * Настройка последовательного порта, ввод строки,
 * сортировка заглавных букв и вывод результата.
 */
void setup() {
  Serial.begin(9600); // Инициализация последовательного порта

  // Ожидание подключения Serial
  while (!Serial);

  printTitle(3, 4, 2);

  char str[MAX_LENGTH] = ""; ///< Буфер для хранения введенной строки

  inputVar("Enter one string", str, MAX_LENGTH);

  printAnswer("Original string", str, 25);

  int strLength = strlen(str); ///< Длина введенной строки
  bool isSorted = false; ///< Флаг: была ли произведена сортировка

  // Сортировка методом выбора только заглавных букв
  for (int i = 0; i < strLength - 1; i++) {
    if (isupper(str[i]) && isalpha(str[i])) { // Проверка: заглавная буква?
      for (int j = i + 1; j < strLength; j++) {
        if (isupper(str[j]) && isalpha(str[j])) { // Только между заглавными
          if (str[i] > str[j]) { // Обмен при нарушении порядка
            char temp = str[i];
            str[i] = str[j];
            str[j] = temp;
            isSorted = true; // Отмечаем, что сортировка происходила
          }
        }
      }
    }
  }

  // Вывод результата
  if (!isSorted) {
    printAnswer("No sorting!");
  } else {
    printAnswer("Sorted string", str, 25);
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