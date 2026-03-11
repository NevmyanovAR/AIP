#include <Arduino.h>
#include <ctype.h>

const int MAX_LENGTH = 64; ///< Максимальный размер буфера для строки

void printTitle(int module, int seminar, int task, int lineLength = 80) {
  // Верхняя линия
  for (int i = 0; i < lineLength; i++) Serial.print("*");
  Serial.println();

  // Текст: "Seminar X.XX. Task №XX"
  String text = "Seminar " + String(module) + "." + (seminar < 10 ? "0" : "") +
                String(seminar) + ". Task №" + (task < 10 ? "0" : "") +
                String(task);

  int padding = (lineLength - text.length()) / 2;
  int extra = (lineLength - text.length()) % 2;

  Serial.print("*");
  for (int i = 0; i < padding; i++) Serial.print(" ");
  Serial.print(text);
  for (int i = 0; i < padding + extra; i++) Serial.print(" ");
  Serial.println("*");

  // Нижняя линия
  for (int i = 0; i < lineLength; i++) Serial.print("*");
  Serial.println("\n");
}

void printAnswer(const char *label, int number, int labelWidth = 0,
                 int numberWidth = 0, bool fillNumber = false,
                 char fillChar = ' ') {
  // Печать метки слева
  Serial.print(label);
  int labelLen = strlen(label);
  for (int i = labelLen; i < labelWidth; i++) {
    Serial.print(" ");
  }
  Serial.print(": ");

  // Печать числа справа с шириной
  String numStr = String(number);
  int numLen = numStr.length();
  if (fillNumber && numberWidth > numLen) {
    for (int i = 0; i < numberWidth - numLen; i++) {
      Serial.print(fillChar);
    }
    Serial.print(numStr);
  } else {
    // Просто выравнивание по правому краю без заполнения
    for (int i = numLen; i < numberWidth; i++) {
      Serial.print(" ");
    }
    Serial.print(numStr);
  }
  Serial.println();
}

void printAnswer(const char *label, const char *value, int labelWidth = 0,
                 int valueWidth = 0) {
  Serial.print(label);
  int labelLen = strlen(label);
  for (int i = labelLen; i < labelWidth; i++) {
    Serial.print(" ");
  }
  Serial.print(": ");

  int valLen = strlen(value);
  for (int i = valLen; i < valueWidth; i++) {
    Serial.print(" ");
  }
  Serial.print(value);
  Serial.println();
}

void printAnswer(const char *label, int labelWidth = 0) {
  Serial.print(label);
  int len = strlen(label);
  for (int i = len; i < labelWidth; i++) {
    Serial.print(" ");
  }
  Serial.println();
}

/**
 * Печать массива строк (через char**)
 *
 * @param title - заголовок
 * @param stringsArray - массив указателей на строки (char**)
 * @param arrayLength - количество строк
 * @param stringWidth - минимальная ширина колонки значений
 */
void printAnswer(const char *title, char **stringsArray, int arrayLength,
                 int titleWidth = 0, int stringWidth = 0) {

  // Ширина номера (0 → "0", 15 → "15", 100 → "100")
  int numWidth = 1;
  int temp = arrayLength;
  while (temp >= 10) {
    temp /= 10;
    numWidth++;
  }

  // Заголовок
  Serial.println(title);

  for (int i = 0; i < arrayLength; i++) {
    // Печать префикса: "  String №"
    String s = "  String №";

    // Ведущие нули
    int digits = 1;
    if (i == 0)
      digits = 1;
    else
      for (int n = i; n >= 10; n /= 10) digits++;

    for (int j = 0; j < numWidth - digits; j++) {
      s += "0";
    }
    s += String(i) + ": ";
    char buf[MAX_LENGTH];
    s.toCharArray(buf, MAX_LENGTH);
    printAnswer(buf, stringsArray[i], stringWidth);
  }
}

void inputVar(const char *prompt, int *n, int promptWidth = 0) {
  // Печать приглашения
  Serial.print(prompt);
  int len = strlen(prompt);
  for (int i = len; i < promptWidth; i++) Serial.print(" ");
  Serial.println(": ");

  // Ожидание ввода
  while (!Serial.available()) {
    delay(10);
  }

  String input = Serial.readStringUntil('\n');
  input.trim(); // Убираем \r\n

  while (!input.toInt()) {
    Serial.println("Invalid input. Try again.");
    Serial.print("Enter integer: ");
    while (!Serial.available())
      ;
    input = Serial.readStringUntil('\n');
    input.trim();
  }

  *n = input.toInt();
}

void inputVar(const char *prompt, char *str, size_t maxSize,
              int promptWidth = 0) {
  Serial.print(prompt);
  int len = strlen(prompt);
  for (int i = len; i < promptWidth; i++) Serial.print(" ");
  Serial.print(": ");

  while (!Serial.available()) {
    delay(10);
  }

  String input = Serial.readStringUntil('\n');
  input.trim();
  Serial.println();

  // Копируем в буфер с ограничением
  input.toCharArray(str, MAX_LENGTH);
}

void inputVar(const char *titleStringsArray, const char *titleEachString,
              char **inputStrings, int arrayLength, int maxArrayLength = 10,
              int maxStringLen = 25, int titleWidth = 0) {
  // Вычисляем ширину номера (для №0, №00 и т.д.)
  int arrayLengthWidth = 1;
  int temp = maxArrayLength;
  while (temp >= 10) {
    temp /= 10;
    arrayLengthWidth++;
  }

  Serial.println(titleStringsArray);

  // Ввод каждой строки
  for (int index = 0; index < arrayLength; index++) {
    // Печать префикса
    String s = "  " + String(titleEachString) + " №";
    for (int i = 0; i < arrayLengthWidth - String(index).length(); i++) {
      s += "0"; // Дополняем нулями
    }
    s += String(index);
    char buf[MAX_LENGTH];
    s.toCharArray(buf, MAX_LENGTH);
    inputVar(buf, inputStrings[index], MAX_LENGTH, maxStringLen);
  }
}