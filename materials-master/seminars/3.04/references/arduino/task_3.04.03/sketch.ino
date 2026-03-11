/**
 * @file sketch.ino
 * @brief Дублирование четных цифр в строке.
 *
 * Программа считывает строку с последовательного порта,
 * находит четные цифры (0,2,4,6,8) и заменяет каждую из них двумя нулями ("00").
 * Остальные символы остаются без изменений. Результат выводится на экран.
 */

#include <Arduino.h>
#include <ctype.h>
#include "utils_arduino.h"

const int MAX_BUFFER = 64; ///< Максимальный размер буфера для строки

/**
 * @brief Инициализация и выполнение основной логики программы.
 *
 * Настройка последовательного порта, ввод строки,
 * обработка четных цифр (замена на "00") и вывод результата.
 */
void setup() {
  Serial.begin(9600); // Инициализация последовательного порта
  while (!Serial);    // Ожидание подключения Serial

  printTitle(3, 4, 3);

  char str[MAX_BUFFER] = ""; // Буфер для хранения введенной строки
  inputVar("Enter one string", str, MAX_BUFFER);

  printAnswer("Original string", str, 25);
  int originalLength = strlen(str);
  printAnswer("Original length", originalLength, 25, 3, false);

  bool isChanged = false;     ///< Флаг: были ли внесены изменения в строку
  int currentIndex = 0;       ///< Текущая позиция в строке
  int currentLength = originalLength; ///< Текущая длина строки (может увеличиться)

  // Обработка строки: замена четных цифр на "00"
  while (currentIndex < currentLength) {
    if (isdigit(str[currentIndex])) {
      int digitValue = str[currentIndex] - '0'; // Преобразование символа в число

      if (digitValue % 2 == 0) { // Проверка: четная ли цифра?
        isChanged = true;

        // Сдвиг символов вправо на 2 позиции для вставки "00"
        for (int i = currentLength - 1; i >= currentIndex; i--) {
          str[i + 2] = str[i];
        }

        str[currentIndex]     = '0'; // Вставка первого нуля
        str[currentIndex + 1] = '0'; // Вставка второго нуля

        currentLength += 2;   // Увеличение длины строки
        currentIndex += 3;    // Переход к следующему символу после вставленных
      } else {
        currentIndex++; // Нечетная цифра — просто переходим дальше
      }
    } else {
      currentIndex++; // Не цифра — переходим дальше
    }
  }

  str[currentLength] = '\0'; // Завершаем строку нулем

  // Вывод результата
  if (!isChanged) {
    printAnswer("No changes in string!");
  } else {
    printAnswer("Changed string", str, 25);
    printAnswer("New length", currentLength, 25, 3, false);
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