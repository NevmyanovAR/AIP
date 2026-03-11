#include <iostream>
#include <cctype>
#include <fstream>
#include <string>
#include "ioutils.hpp"

using namespace std;

int checkCode(string &filename) {
  int curlyOpen, curlyClose, roundOpen, roundClose;
  curlyOpen = curlyClose = roundOpen = roundClose = 0;
  // число открытых и закрытых фигурных и круглых скобок
  bool more1 = true, more2 = true;
  // флаги – закрытая скобка не предшествует открытой
  string s;
  fstream fin;
  fin.open(filename);
  if (fin) {
    printAnswer("File content:");
    while (!fin.eof() && more1 && more2) {
      getline(fin, s);
      cout << s << endl;
      for (int i = 0; i < s.length() && more1 && more2; i++) {
        switch (s[i]) {
          case '{':
            curlyOpen++;
            break;
          case '}':
            curlyClose++;
            break;
          case '(':
            roundOpen++;
            break;
          case ')':
            roundClose++;
            break;
        }
        if (curlyClose > curlyOpen)
          more1 = false;
        if (roundClose > roundOpen)
          more2 = false;
      }
    }
    fin.close();

    if (!more1)
      return 1;
    if (!more2)
      return 2;
    if (curlyClose != curlyOpen)
      return 3;
    if (roundClose != roundOpen)
      return 4;
    if (curlyClose == curlyOpen && roundClose == roundOpen)
      return 0;
  }
  return 5;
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