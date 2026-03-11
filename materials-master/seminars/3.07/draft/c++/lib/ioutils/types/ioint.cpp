#include "ioint.hpp"
#include "../core/format.hpp"
#include "../core/utils.hpp"
#include <iostream>
#include <limits>

void inputVar(const std::string &title, int *value, std::istream &sin,
              std::ostream &sout, const IntInputFormat format) {
  bool valid = false;
  long inputValue;
  while (!valid) {
    if (!title.empty())
      sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ": ";

    if (sin >> inputValue && inputValue >= format.minValue &&
        inputValue <= format.maxValue) {
      valid = true;
      *value = inputValue;
    } else {
      printMessage("Invalid or out of range [" +
                   std::to_string(format.minValue) + ", " +
                   std::to_string(format.maxValue) + "]. Try again.\n");
      sin.clear();
      sin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
  }
  sin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printAnswer(const std::string &title, const int value, std::ostream &sout,
                 const IntOutputFormat format) {
  if (!title.empty())
    sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ": ";
  if (format.fillEnabled)
    sout << SETFILL(format.fillChar);
  sout << SETW(format.fieldWidth) << RIGHT << value;
  sout << SETFILL(' ');
  if (format.newLine)
    sout << "\n";
}