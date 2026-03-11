#include <Arduino.h>
#include <ctype.h>
#include "utils_arduino.h"

int findSubStrings(int k1, char **mas1, char **subStrings, int nom[]) {
  
}

int findNumberOfSubString(int subStringsNumber, char **subStrings) {
  
}

bool modifeString(char *s) {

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