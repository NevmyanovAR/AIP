/**
 * @file utils.cpp
 * @brief Реализация вспомогательных функций и форматов ввода/вывода
 * (utils.hpp).
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include "core/utils.hpp"
#include <iostream>
#include <limits>

void printTitle(const int module, const int seminar, const int task,
                const int subtask, std::ostream &sout) {
  sout << SETFILL('*') << SETW(defaultLineWidth) << ""
       << "\n";
  const int textLength = 22 + ((subtask != -1) ? 3 : 0);
  const int spaceLength = defaultLineWidth - textLength;
  sout << SETFILL(' ') << SETW(spaceLength / 2) << LEFT << "*";

  sout << RIGHT << "Seminar " << SETW(1) << module << ".";
  sout << SETFILL('0') << SETW(2) << seminar;
  sout << ". Task №" << SETFILL('0') << SETW(2) << task;
  if (subtask != -1)
    sout << "." << subtask;
  sout << SETFILL(' ') << SETW(spaceLength / 2 + spaceLength % 2) << RIGHT
       << "*"
       << "\n";
  sout << SETFILL('*') << SETW(defaultLineWidth) << ""
       << "\n\n";
}

void printMessage(const std::string &message, std::ostream &sout) {
  int lineCount = message.length() / defaultLineWidth;
  lineCount += message.length() % defaultLineWidth > 0 ? 1 : 0;
  for (int i = 0; i < lineCount; i++)
    sout << message.substr(i * defaultLineWidth, defaultLineWidth) << "\n";
}

int getNumberWidth(int n) {
  if (n == 0)
    return 1;
  int w = 0;
  if (n < 0) {
    w = 1;
    n = -n;
  }
  while (n > 0) {
    w++;
    n /= 10;
  }
  return w;
}

IntInputFormat defaultIntInputFormat() {
  IntInputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.minValue = std::numeric_limits<int>::min();
  format.maxValue = std::numeric_limits<int>::max();
  return format;
}

IntOutputFormat defaultIntOutputFormat() {
  IntOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = getNumberWidth(std::numeric_limits<int>::min() + 1);
  format.fillEnabled = false;
  format.fillChar = ' ';
  format.newLine = true;
  return format;
}

IntArrayInputFormat defaultIntArrayInputFormat() {
  IntArrayInputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.titleEachStringWidth = defaultTitleWidth;
  format.maxSize = 10;
  format.minValue = std::numeric_limits<int>::min();
  format.maxValue = std::numeric_limits<int>::max();
  return format;
}

IntArrayOutputFormat defaultIntArrayOutputFormat() {
  IntArrayOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = getNumberWidth(std::numeric_limits<int>::min() + 1);
  format.fillEnabled = false;
  format.fillChar = ' ';
  format.newLine = true;
  return format;
}

IntMatrixInputFormat defaultIntMatrixInputFormat() {
  IntMatrixInputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.titleEachStringWidth = defaultTitleWidth;
  format.maxRows = 10;
  format.maxCols = 10;
  format.minValue = std::numeric_limits<int>::min();
  format.maxValue = std::numeric_limits<int>::max();
  return format;
}

IntMatrixOutputFormat defaultIntMatrixOutputFormat() {
  IntMatrixOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = getNumberWidth(std::numeric_limits<int>::min() + 1);
  format.fillEnabled = false;
  format.fillChar = ' ';
  format.newLine = true;
  return format;
}

FloatInputFormat defaultFloatInputFormat() {
  FloatInputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.minValue = std::numeric_limits<float>::lowest();
  format.maxValue = std::numeric_limits<float>::max();
  return format;
}

FloatOutputFormat defaultFloatOutputFormat() {
  FloatOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = defaultLineWidth - defaultTitleWidth - 2;
  format.precision = 5;
  format.fixed = true;
  format.newLine = true;
  return format;
}

FloatArrayInputFormat defaultFloatArrayInputFormat() {
  FloatArrayInputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.titleEachStringWidth = defaultTitleWidth;
  format.maxSize = 10;
  format.minValue = std::numeric_limits<float>::lowest();
  format.maxValue = std::numeric_limits<float>::max();
  return format;
}

FloatArrayOutputFormat defaultFloatArrayOutputFormat() {
  FloatArrayOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = defaultLineWidth - defaultTitleWidth - 2;
  format.precision = 5;
  format.fixed = true;
  format.newLine = true;
  return format;
}

FloatMatrixInputFormat defaultFloatMatrixInputFormat() {
  FloatMatrixInputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.titleEachStringWidth = defaultTitleWidth;
  format.maxRows = 10;
  format.maxCols = 10;
  format.minValue = std::numeric_limits<float>::lowest();
  format.maxValue = std::numeric_limits<float>::max();
  return format;
}

FloatMatrixOutputFormat defaultFloatMatrixOutputFormat() {
  FloatMatrixOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = defaultLineWidth - defaultTitleWidth - 2;
  format.precision = 5;
  format.fixed = true;
  format.newLine = true;
  return format;
}

StringInputFormat defaultStringInputFormat() {
  StringInputFormat format;
  format.titleWidth = defaultTitleWidth;
  return format;
}

StringOutputFormat defaultStringOutputFormat() {
  StringOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = defaultLineWidth - 2;
  format.newLine = true;
  return format;
}

StringArrayInputFormat defaultStringArrayInputFormat() {
  StringArrayInputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.titleEachStringWidth = defaultTitleWidth;
  format.maxSize = 10;
  return format;
}

StringArrayOutputFormat defaultStringArrayOutputFormat() {
  StringArrayOutputFormat format;
  format.titleWidth = defaultTitleWidth;
  format.fieldWidth = defaultLineWidth - 2;
  format.newLine = true;
  return format;
}