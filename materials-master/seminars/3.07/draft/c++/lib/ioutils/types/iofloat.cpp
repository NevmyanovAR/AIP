#include "iofloat.hpp"
#include "../core/format.hpp"
#include "../core/utils.hpp"
#include "../types/ioint.hpp"
#include <iostream>
#include <limits>

void inputVar(const std::string &title, float *value, std::istream &sin,
              std::ostream &sout, const FloatInputFormat format) {
  bool valid = false;
  double inputValue;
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

void printAnswer(const std::string &title, const float value,
                 std::ostream &sout, const FloatOutputFormat format) {
  if (!title.empty())
    sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ": ";
  if (format.fixed)
    sout << FIXED;
  sout << PREC(format.precision);
  sout << SETW(format.fieldWidth) << RIGHT << value;
  sout << SETFILL(' ');
  if (format.newLine)
    sout << "\n";
}