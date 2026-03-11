#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
#include <limits>
#include "ioutils.hpp"

using namespace std;

bool fillFile(string &fileName) {
  ofstream fout;
  fout.open(fileName);
  if (fout.is_open()) {
    double a;
    cout << "Input numbers, end of input is letter:\n";
    do {
      cout << "Input number: ";
      cin >> a;
      if (!cin.fail())
        fout << " " << a;
    } while (!cin.fail());
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  } else
    return false;
  fout.close();
  return true;
}

bool sumNumberFronFile(string &fileName, int *count) {
  ifstream fin;
  fin.open(fileName);
  if (!fin)
    return false;
  else {
    double a;
    *count = 0;
    while (!fin.eof()) {
      fin >> a;
      if (a > 0)
        (*count)++;
    }
  }
  fin.close();
  return true;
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
