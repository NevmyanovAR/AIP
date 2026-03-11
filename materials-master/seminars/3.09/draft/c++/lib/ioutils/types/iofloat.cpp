/**
 * @file iofloat.cpp
 * @brief Реализация ввода/вывода для вещественных чисел и массивов/матриц
 * (types/iofloat.hpp).
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include "types/iofloat.hpp"
#include "core/format.hpp"
#include "core/utils.hpp"
#include "types/ioint.hpp"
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

void inputVar(const std::string &title, int *size, float *value,
              std::istream &sin, std::ostream &sout,
              const FloatArrayInputFormat format) {
  printMessage(title, sout);
  IntInputFormat intFormat;
  intFormat.titleWidth = format.titleWidth;
  intFormat.minValue = 1;
  intFormat.maxValue = format.maxSize;
  inputVar("Enter size of array", size, sin, sout, intFormat);

  FloatInputFormat floatFormat;
  floatFormat.titleWidth = format.titleEachStringWidth;
  floatFormat.minValue = format.minValue;
  floatFormat.maxValue = format.maxValue;
  for (int index = 0; index < *size; index++)
    inputVar("  Enter array element #" + std::to_string(index), value + index,
             sin, sout, floatFormat);
}

void inputVar(const std::string &title, int *rows, int *cols, float *value,
              std::istream &sin, std::ostream &sout,
              const FloatMatrixInputFormat format) {
  printMessage(title, sout);
  IntInputFormat intFormat;
  intFormat.titleWidth = format.titleWidth;
  intFormat.minValue = 1;
  intFormat.maxValue = format.maxRows;
  inputVar("Enter number of rows", rows, sin, sout, intFormat);
  intFormat.maxValue = format.maxCols;
  inputVar("Enter number of columns", cols, sin, sout, intFormat);

  FloatInputFormat floatFormat;
  floatFormat.titleWidth = format.titleEachStringWidth;
  floatFormat.minValue = format.minValue;
  floatFormat.maxValue = format.maxValue;
  for (int row = 0; row < *rows; row++)
    for (int col = 0; col < *cols; col++)
      inputVar("  Enter matrix element for [" + std::to_string(row) + "] [" +
                   std::to_string(col) + "]",
               value + row * *cols + col, sin, sout, floatFormat);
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

void printAnswer(const std::string &title, const int size, const float *value,
                 std::ostream &sout, const FloatArrayOutputFormat format) {
  if (!title.empty())
    sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ":\n";
  FloatOutputFormat floatFormat;
  floatFormat.titleWidth = 0;
  floatFormat.fieldWidth = format.fieldWidth;
  floatFormat.fixed = format.fixed;
  floatFormat.precision = format.precision;
  floatFormat.newLine = false;
  for (int index = 0; index < size; index++)
    printAnswer("", value[index], sout, floatFormat);
  if (format.newLine)
    sout << "\n";
}

void printAnswer(const std::string &title, const int rows, const int cols,
                 const float *value, std::ostream &sout,
                 const FloatMatrixOutputFormat format) {
  sout << SETFILL(' ') << SETW(format.titleWidth) << LEFT << title << ":\n";
  FloatArrayOutputFormat floatArrayFormat;
  floatArrayFormat.titleWidth = 0;
  floatArrayFormat.fieldWidth = format.fieldWidth;
  floatArrayFormat.precision = format.precision;
  floatArrayFormat.fixed = format.fixed;
  floatArrayFormat.newLine = true;
  for (int row = 0; row < rows; row++)
    printAnswer("", cols, value + row * cols, sout, floatArrayFormat);
}