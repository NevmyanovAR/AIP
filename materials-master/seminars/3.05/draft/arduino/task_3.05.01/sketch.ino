#include <Arduino.h>
#include "utils_arduino.h"
#include <ctype.h>

bool change(char *str) {
  
}

void setup() {
  Serial.begin(9600);
  while (!Serial)
    ; // Ждём подключения Serial (для совместимости с некоторыми платами)

  printTitle(3, 5, 1);

  char str[MAX_LENGTH] = {0};

  inputVar("Enter one string", str);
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