#include <iostream>
#include <cctype>
#include <fstream>
#include <string>
#include "ioutils.hpp"

using namespace std;

int checkCode(string &filename) {
  
}

int main() {
  printTitle(3, 6, 1);

  string fileName;

  inputVar("Input file name", &fileName, 30);

  int resultCode = checkCode(fileName);

  printAnswer("File processing result:");
  if (resultCode == 0)
    printAnswer("Balance in all!");
  if (resultCode == 1)
    printAnswer("} before {");
  if (resultCode == 2)
    printAnswer(") before (");
  if (resultCode == 3)
    printAnswer("No balance in {}");
  if (resultCode == 4)
    printAnswer("No balance in ()");
  if (resultCode == 5)
    printAnswer("File not found!");

  return 0;
}