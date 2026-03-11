#include <iostream>
#include <cctype>
#include <string>
#include "../utils.h"

using namespace std;

int findSubStrings(int k1, string mas1[], string subStrings[], int nom[]) {
  
}

int findNumberOfSubString(int subStringsNumber, string subStrings[]) {
  
}

bool modifeString(string &s) {
  
}

int main() {
  printTitle(3, 5, 4);

  int stringsNumber;

  inputVar("Input array legths", &stringsNumber, 25);
  string strings[stringsNumber], subStrings[5 * stringsNumber];
  int stringsIndexForSubstrings[5 * stringsNumber];
  inputVar("Input array of strings", "Input string", strings, stringsNumber, 10,
           25);
  printAnswer("Original strings", strings, stringsNumber, 25);

  int subStringsNumber =
      findSubStrings(stringsNumber, strings, subStrings, stringsIndexForSubstrings);
  if (!subStringsNumber)
    printAnswer("Array is empty!");
  else
    printAnswer("New substrings", subStrings, subStringsNumber, 25);

  if (subStringsNumber == 0)
    printAnswer("No substrings!");
  else {
    printAnswer("Substrings", subStrings, subStringsNumber, 25);

    int foundedSubString = findNumberOfSubString(subStringsNumber, subStrings);

    if (foundedSubString == -1)
      printAnswer("No necessary substrings!");
    else {
      printAnswer("Necessary substring", subStrings[foundedSubString], 25);
      if (modifeString(strings[stringsIndexForSubstrings[foundedSubString]]))
        printAnswer("Changed string", strings[stringsIndexForSubstrings[foundedSubString]], 25);
      else
        printAnswer("No changes in string!");
    }
  }
  return 0;
}