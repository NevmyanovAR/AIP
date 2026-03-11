#include <Arduino.h>
#include <ctype.h>
#include "utils_arduino.h"

void strCopy(char *dest, const char *src, size_t size) {
  size_t i;
  for (i = 0; i < size - 1 && src[i] != '\0'; i++) {
    dest[i] = src[i];
  }
  dest[i] = '\0';
}

bool change(int stringsNumber, char **strings) {
  if (stringsNumber <= 1)
    return false;

  int num[stringsNumber]; // поддержка до 10 строк
  bool flag = false;
  bool f;

  // Подсчет цифр
  for (int i = 0; i < stringsNumber; i++) {
    num[i] = 0;
    char *s = strings[i];
    for (int j = 0; s[j] != '\0'; j++) {
      if (isdigit(s[j])) {
        num[i]++;
      }
    }
  }

  // Сортировка пузырьком
  do {
    f = true;
    for (int i = 0; i < stringsNumber - 1; i++) {
      if (num[i] > num[i + 1]) {
        f = false;
        flag = true;

        // Обмен указателей — безопасно и быстро
        char *temp = strings[i];
        strings[i] = strings[i + 1];
        strings[i + 1] = temp;

        // Обмен счетчиков
        int tempNum = num[i];
        num[i] = num[i + 1];
        num[i + 1] = tempNum;
      }
    }
  } while (!f);

  return flag;
}

void setup() {
  Serial.begin(9600);
  while (!Serial);
  int stringsNumber;
  inputVar("Input array legths", &stringsNumber, 25);

  char buffers[stringsNumber][MAX_LENGTH];

  char *stringPtrs[stringsNumber];
  for (int i = 0; i < stringsNumber; i++) {
    stringPtrs[i] = buffers[i];
  }

  inputVar("Input array of strings", "Input string", stringPtrs, stringsNumber, 10,
           25);
  printAnswer("Original strings", stringPtrs, stringsNumber, 25);

  if (change(stringsNumber, strings))
    printAnswer("Changed strings", stringPtrs, stringsNumber, 25);
  else
    printAnswer("No changes in strings!");
  return 0;
}

void loop() {
  // Ничего не делаем
}