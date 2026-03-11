#include <Arduino.h>
#include <ctype.h>
#include "utils_arduino.h"

int findSubStrings(int k1, char **mas1, char **subStrings, int nom[]) {
  int n, i, j, j1, j2;
  int subStringsNumber = 0;
  for (i = 0; i < k1; ++i) {
    j = 0;
    n = strlen(mas1[i]);
    j1 = -1;
    j2 = -1;
    while (j < n - 1)
      if (mas1[i][j] == '/' && mas1[i][j + 1] == '*') {
        j1 = j + 2;
        j = j + 2;
        while (j < n - 1 && j2 == -1)
          if (mas1[i][j] == '*' && mas1[i][j + 1] == '/')
            j2 = j - 1;
          else
            j = j + 1;
        if (j1 != -1 && j2 != -1 && j1 <= j2) {
          for (int k = j1; k < j2 + 1; k++)
            subStrings[subStringsNumber][k - j1] = mas1[i][k];
          subStrings[subStringsNumber][j2 - j1 + 1] = '\0';
          nom[subStringsNumber++] = i;
        }
        j1 = -1;
        j2 = -1;
      } else
        j = j + 1;
  }
  return subStringsNumber;
}

int findNumberOfSubString(int subStringsNumber, char **subStrings) {
  int i, j, max, maxi;
  max = 0;
  maxi = -1;
  for (i = 0; i < subStringsNumber; ++i) {
    j = 0;
    while (j < strlen(subStrings[i]) && isdigit(subStrings[i][j])) ++j;
    if (j > max) {
      max = j;
      maxi = i;
    }
  }
  return maxi;
}

bool modifeString(char *s) {
  bool f = false;
  int i;
  for (i = 0; i < strlen(s); ++i)
    if (s[i] >= 'A' && s[i] <= 'J') {
      f = true;
      s[i] = s[i] - 'A' + '0';
    };
  return f;
}

void setup() {
  Serial.begin(9600);
  while (!Serial) {}
  int stringsNumber;
  inputVar("Input array legths", &stringsNumber, 25);

  char buffers[stringsNumber][MAX_LENGTH];
  char subbuffers[5 * stringsNumber][MAX_LENGTH];
  int stringsIndexForSubstrings[5 * stringsNumber];

  char *stringPtrs[stringsNumber];
  char *subStringPtrs[5 * stringsNumber];
  for (int i = 0; i < stringsNumber; i++) {
    stringPtrs[i] = buffers[i];
  }
  for (int i = 0; i < 5 * stringsNumber; i++) {
    subStringPtrs[i] = subbuffers[i];
  }

  inputVar("Input array of strings", "Input string", stringPtrs, stringsNumber,
           10, 25);
  printAnswer("Original strings", stringPtrs, stringsNumber, 25);

  int subStringsNumber = findSubStrings(
      stringsNumber, stringPtrs, subStringPtrs, stringsIndexForSubstrings);
  if (!subStringsNumber)
    printAnswer("Array of substrings is empty!");
  else
    printAnswer("New substrings", subStringPtrs, subStringsNumber, 25);

  if (subStringsNumber == 0)
    printAnswer("No substrings!");
  else {
    printAnswer("Substrings", subStringPtrs, subStringsNumber, 25);

    int foundedSubString =
        findNumberOfSubString(subStringsNumber, subStringPtrs);

    if (foundedSubString == -1)
      printAnswer("No necessary substrings!");
    else {
      printAnswer("Necessary substring", subStringPtrs[foundedSubString], 25);
      if (modifeString(stringPtrs[stringsIndexForSubstrings[foundedSubString]]))
        printAnswer("Changed string",
                    stringPtrs[stringsIndexForSubstrings[foundedSubString]],
                    25);
      else
        printAnswer("No changes in string!");
    }
  }
}

void loop() {
  // Ничего не делаем
}