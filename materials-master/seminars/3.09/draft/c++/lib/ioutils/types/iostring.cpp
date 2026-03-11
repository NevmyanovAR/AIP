/**
 * @file iostring.cpp
 * @brief Реализация ввода/вывода для строк и массивов строк
 * (types/iostring.hpp).
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include "types/iostring.hpp"
#include "types/ioint.hpp"
#include "core/format.hpp"
#include "core/utils.hpp"
#include <iostream>
#include <limits>

void inputVar(const std::string &title, std::string *value, std::istream &sin,
              std::ostream &sout, const StringInputFormat format) {
  if (!title.empty())
    sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ": ";

  std::getline(sin, *value);
}

void inputVar(const std::string &title, int *size, std::string *value,
              std::istream &sin, std::ostream &sout,
              const StringArrayInputFormat format) {
  printMessage(title, sout);
  IntInputFormat intFormat;
  intFormat.titleWidth = format.titleWidth;
  intFormat.minValue = 1;
  intFormat.maxValue = format.maxSize;
  inputVar("Enter size of array", size, sin, sout, intFormat);

  StringInputFormat stringFormat;
  stringFormat.titleWidth = format.titleEachStringWidth;
  for (int index = 0; index < *size; index++)
    inputVar("  Enter array element #" + std::to_string(index), value + index,
             sin, sout, stringFormat);
}

void printAnswer(const std::string &title, const std::string value,
                 std::ostream &sout, const StringOutputFormat format) {
  if (!title.empty())
    sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ": ";
  sout << SETW(format.fieldWidth) << LEFT << value;
  sout << SETFILL(' ');
  if (format.newLine)
    sout << "\n";
}

void printAnswer(const std::string &title, const int size,
                 const std::string *value, std::ostream &sout,
                 const StringArrayOutputFormat format) {
  if (!title.empty())
    sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ":\n";
  StringOutputFormat stringFormat;
  stringFormat.titleWidth = 0;
  stringFormat.fieldWidth = format.fieldWidth;
  stringFormat.newLine = true;
  for (int index = 0; index < size; index++)
    printAnswer("", value[index], sout, stringFormat);
  if (format.newLine)
    sout << "\n";
}