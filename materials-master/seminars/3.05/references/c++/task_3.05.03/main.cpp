#include <iostream>
#include <cctype>
#include <string>
#include "../utils.h"

using namespace std;

int modifeStringArray(int stringsNumber, string *stringArray) {
  int i, j, k = 0;

  for (i = 0; i < stringsNumber; i++) {
    for (j = 0; j < stringArray[i].length() && stringArray[i][j] != '0'; j++)
      ;
    if (j < stringArray[i].length())
      stringArray[k++] = stringArray[i];
  }
  return k;
}

int main() {
  printTitle(3, 5, 3);

  int stringsNumber;

  inputVar("Input array legths", &stringsNumber, 25);
  string strings[stringsNumber];
  inputVar("Input array of strings", "Input string", strings, stringsNumber, 10,
           25);
  printAnswer("Original strings", strings, stringsNumber, 25);

  int newStringsNumber = modifeStringArray(stringsNumber, strings);
  if (!newStringsNumber)
    printAnswer("Array is empty!");
  else if (stringsNumber == newStringsNumber)
    printAnswer("No changes in array!");
  else
    printAnswer("Changed strings", strings, newStringsNumber, 25);
  return 0;
}