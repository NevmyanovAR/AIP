#include <iostream>
#include <cctype>
#include <string>
#include "../utils.h"

using namespace std;

int findSubStrings(int k1, string mas1[], string subStrings[], int nom[]) {
  int n, i, j, j1, j2;
  int subStringsNumber = 0;
  for (i = 0; i < k1; ++i) {
    j = 0;
    n = mas1[i].length();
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
          subStrings[subStringsNumber].assign(mas1[i], j1, j2 - j1 + 1);
          nom[subStringsNumber++] = i;
        }
        j1 = -1;
        j2 = -1;
      } else
        j = j + 1;
  }
  return subStringsNumber;
}

int findNumberOfSubString(int subStringsNumber, string subStrings[]) {
  int i, j, max, maxi;
  max = 0;
  maxi = -1;
  for (i = 0; i < subStringsNumber; ++i) {
    j = 0;
    while (j < subStrings[i].length() && isdigit(subStrings[i][j])) ++j;
    if (j > max) {
      max = j;
      maxi = i;
    }
  }
  return maxi;
}

bool modifeString(string &s) {
  bool f = false;
  int i;
  for (i = 0; i < s.length(); ++i)
    if (s[i] >= 'A' && s[i] <= 'J') {
      f = true;
      s[i] = s[i] - 'A' + '0';
    };
  return f;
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
    printAnswer("Array of substrings is empty!");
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