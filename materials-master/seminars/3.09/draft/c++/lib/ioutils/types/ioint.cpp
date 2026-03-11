/**
 * @file ioint.cpp
 * @brief Реализация ввода/вывода для целых чисел и массивов/матриц
 * (types/ioint.hpp).
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include "types/ioint.hpp"
#include "core/format.hpp"
#include "core/utils.hpp"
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

void inputVar(const std::string &title, int *size, int *value,
              std::istream &sin, std::ostream &sout,
              const IntArrayInputFormat format) {
  printMessage(title, sout);
  IntInputFormat intFormat;
  intFormat.titleWidth = format.titleWidth;
  intFormat.minValue = 1;
  intFormat.maxValue = format.maxSize;
  inputVar("Enter size of array", size, sin, sout, intFormat);

  intFormat.titleWidth = format.titleEachStringWidth;
  intFormat.minValue = format.minValue;
  intFormat.maxValue = format.maxValue;
  for (int index = 0; index < *size; index++)
    inputVar("  Enter array element #" + std::to_string(index), value + index,
             sin, sout, intFormat);
}

void inputVar(const std::string &title, int *rows, int *cols, int *value,
              std::istream &sin, std::ostream &sout,
              const IntMatrixInputFormat format) {
  printMessage(title, sout);
  IntInputFormat intFormat;
  intFormat.titleWidth = format.titleWidth;
  intFormat.minValue = 1;
  intFormat.maxValue = format.maxRows;
  inputVar("Enter number of rows", rows, sin, sout, intFormat);
  intFormat.maxValue = format.maxCols;
  inputVar("Enter number of columns", cols, sin, sout, intFormat);

  intFormat.titleWidth = format.titleEachStringWidth;
  intFormat.minValue = format.minValue;
  intFormat.maxValue = format.maxValue;
  for (int row = 0; row < *rows; row++)
    for (int col = 0; col < *cols; col++)
      inputVar("  Enter matrix element for [" + std::to_string(row) + "] [" +
                   std::to_string(col) + "]",
               value + row * *cols + col, sin, sout, intFormat);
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

void printAnswer(const std::string &title, const int size, const int *value,
                 std::ostream &sout, const IntArrayOutputFormat format) {
  if (!title.empty())
    sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ":\n";
  IntOutputFormat intFormat;
  intFormat.titleWidth = 0;
  intFormat.fieldWidth = format.fieldWidth;
  intFormat.fillEnabled = format.fillEnabled;
  intFormat.fillChar = format.fillChar;
  intFormat.newLine = false;
  for (int index = 0; index < size; index++)
    printAnswer("", value[index], sout, intFormat);
  if (format.newLine)
    sout << "\n";
}

void printAnswer(const std::string &title, const int rows, const int cols,
                 const int *value, std::ostream &sout,
                 const IntMatrixOutputFormat format) {
  sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ":\n";
  IntArrayOutputFormat intArrayFormat;
  intArrayFormat.titleWidth = 0;
  intArrayFormat.fieldWidth = format.fieldWidth;
  intArrayFormat.fillEnabled = format.fillEnabled;
  intArrayFormat.fillChar = format.fillChar;
  intArrayFormat.newLine = true;
  for (int row = 0; row < rows; row++)
    printAnswer("", cols, value + row * cols, sout, intArrayFormat);
}