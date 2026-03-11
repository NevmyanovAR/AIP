#include <Arduino.h>
#include <ctype.h>
#include "utils_arduino.h"

int modifeStringArray(int stringsNumber, char **strings) {
  int i, j, k = 0;

  for (i = 0; i < stringsNumber; i++) {
    for (j = 0; j < strlen(strings[i]) && strings[i][j] != '0'; j++)
      ;
    if (j < strlen(strings[i]))
      strings[k++] = strings[i];
  }
  return k;
}

void setup() {
  Serial.begin(9600);
  while (!Serial)
    ;
  int stringsNumber;
  inputVar("Input array legths", &stringsNumber, 25);

  char buffers[stringsNumber][MAX_LENGTH];

  char *stringPtrs[stringsNumber];
  for (int i = 0; i < stringsNumber; i++) {
    stringPtrs[i] = buffers[i];
  }

  inputVar("Input array of strings", "Input string", stringPtrs, stringsNumber,
           10, 25);
  printAnswer("Original strings", stringPtrs, stringsNumber, 25);
  
  int newStringsNumber = modifeStringArray(stringsNumber, stringPtrs);
  if (!newStringsNumber)
    printAnswer("Array is empty!");
  else if (stringsNumber == newStringsNumber)
    printAnswer("No changes in array!");
  else
    printAnswer("Changed strings", stringPtrs, newStringsNumber, 25);
  return 0;
}

void loop() {
  // Ничего не делаем
}