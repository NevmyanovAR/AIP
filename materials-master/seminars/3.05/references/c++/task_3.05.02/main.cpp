#include <iostream>
#include <cctype>
#include <string>
#include "../utils.h"

using namespace std;

bool modifeStringArray(int stringsNumber, string strings[]) {
  string s1;
  int num[stringsNumber], i, j, c;
  bool flag = false, f;

  for (i = 0; i < stringsNumber; i++) {
    num[i] = 0;
    for (j = 0; j < strings[i].length(); j++)
      if (isdigit(strings[i][j]))
        num[i]++;
  }
  
  do {
    f = true;
    for (i = 0; i < stringsNumber - 1; i++)
      if (num[i] > num[i + 1]) {
        f = false;
        flag = true;
        s1 = strings[i];
        strings[i] = strings[i + 1];
        strings[i + 1] = s1;
        c = num[i];
        num[i] = num[i + 1];
        num[i + 1] = c;
      }
  } while (!f);

  return flag;
}

int main() {
  printTitle(3, 5, 2);

  int stringsNumber;

  inputVar("Input array legths", &stringsNumber, 25);
  string strings[stringsNumber];
  inputVar("Input array of strings", "Input string", strings, stringsNumber, 10,
           25);
  printAnswer("Original strings", strings, stringsNumber, 25);

  if (modifeStringArray(stringsNumber, strings))
    printAnswer("Changed strings", strings, stringsNumber, 25);
  else
    printAnswer("No changes in strings!");
  return 0;
}