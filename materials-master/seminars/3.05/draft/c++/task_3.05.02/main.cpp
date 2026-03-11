#include <iostream>
#include <cctype>
#include <string>
#include "../utils.h"

using namespace std;

bool modifeStringArray(int stringsNumber, string strings[]) {
  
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