#include <Arduino.h>
#include "utils_arduino.h"
#include <ctype.h>

const int MAX_STR_LEN = 256;

/**
 * @brief Преобразует строку, заменяя конструкции вида "{буквы}" на точки.
 * Количество точек = длина букв / 2 (целочисленное деление).
 *
 * Работает непосредственно с char[].
 *
 * @param str Массив символов (изменяется по месту)
 * @return true, если были изменения, иначе false
 */
bool change(char *str) {
  bool isChanged = false;
  int len = strlen(str);
  char buffer[MAX_STR_LEN] = {0}; // Временный буфер для новой строки
  int bufIndex = 0;

  for (int i = 0; i < len;) {
    if (str[i] == '{') {
      int pos = i + 1;
      int letterCount = 0;

      // Считаем последовательные буквы после '{'
      while (pos < len && isalpha(str[pos])) {
        letterCount++;
        pos++;
      }

      // Проверяем, что после букв идет '}'
      if (letterCount > 0 && pos < len && str[pos] == '}') {
        int dotCount = letterCount / 2;
        // Добавляем точки в буфер
        for (int j = 0; j < dotCount; j++) {
          buffer[bufIndex++] = '.';
        }
        // Перемещаем указатель за '}'
        i = pos + 1;
        isChanged = true;
        continue;
      }
    }
    // Копируем текущий символ без изменений
    buffer[bufIndex++] = str[i];
    i++;
  }

  // Копируем результат обратно в str
  strcpy(str, buffer);
  return isChanged;
}

void setup() {
  Serial.begin(9600);
  while (!Serial)
    ; // Ждем подключения Serial (для совместимости с некоторыми платами)

  printTitle(3, 5, 1);

  char str[MAX_STR_LEN] = {0};

  inputVar("Enter one string", str, MAX_STR_LEN);
  printAnswer("Original string", str, 25);

  if (change(str)) {
    printAnswer("Changed string", str);
  } else {
    printAnswer("No changes in the string!");
  }
}

void loop() {
  // Ничего не делаем
}