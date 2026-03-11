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