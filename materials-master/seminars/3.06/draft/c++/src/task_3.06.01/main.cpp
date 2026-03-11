#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
#include <limits>
#include "ioutils.hpp"

using namespace std;

bool fillFile(string &fileName) {
  
}

bool sumNumberFronFile(string &fileName, int *count) {
  
}

int main() {
  printTitle(3, 6, 1);

  string fileName;

  inputVar("Input file name", &fileName, 30);

  if (fillFile(fileName)) {
    printAnswer("The nubers are written to file", fileName, 30);
    int count;
    if (sumNumberFronFile(fileName, &count))
      if (count > 0)
        printAnswer("Count of number from file", count, 30);
      else
        printAnswer("No positive numbers in file!");
    else
      printAnswer("Can't read file!");
  } else
    printAnswer("Can't create file!");
  return 0;
}
