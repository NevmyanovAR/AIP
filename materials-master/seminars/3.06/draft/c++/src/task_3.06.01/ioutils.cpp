#include "ioutils.hpp"

void printTitle(int module, int seminar, int task, int subtask,
                int lineLength) {
  std::cout << std::setfill('*') << std::setw(lineLength) << ""
            << "\n";
  const int textLength = 22 + ((subtask != -1) ? 3 : 0);
  const int spaceLength = (lineLength - textLength);
  std::cout << std::setfill(' ') << std::setw(spaceLength / 2) << std::left
            << "*";

  std::cout << std::right << "Seminar " << std::setw(1) << module << ".";
  std::cout << std::setfill('0') << std::setw(2) << seminar;
  std::cout << ". Task №" << std::setfill('0') << std::setw(2) << task;
  if (subtask != -1)
    std::cout << "." << subtask;
  std::cout << std::setfill(' ') << std::setw(spaceLength / 2 + spaceLength % 2)
            << std::right << "*"
            << "\n";
  std::cout << std::setfill('*') << std::setw(lineLength) << ""
            << "\n\n";
}

void printAnswer(std::string firstString, int number, int stringWidth,
                 int numberWidth, bool isNumberFill, char fillChar) {
  std::cout << std::setw(stringWidth) << std::setfill(' ') << std::left
            << firstString << ": ";
  if (isNumberFill)
    std::cout << std::setfill(fillChar);

  std::cout << std::setw(numberWidth) << std::right << number
            << std::setfill(' ') << "\n";
}

void printAnswer(std::string firstString, std::string secondString,
                 int firstStringWidth, int secondStringWidth) {
  std::cout << std::setfill(' ') << std::setw(firstStringWidth) << std::left
            << firstString << ": ";
  std::cout << std::setw(secondStringWidth) << std::left << secondString
            << "\n";
}

void printAnswer(std::string title, std::string stringsArray[], int arrayLength,
                 int titleWidth, int stringsArrayWidth) {
  int arrayLengthWidth = 0;
  int maxArrayLengthTemp = arrayLength;
  while (maxArrayLengthTemp > 0) {
    maxArrayLengthTemp /= 10;
    arrayLengthWidth++;
  }
  std::cout << std::left << title << ":\n";
  for (int index = 0; index < arrayLength; index++)
    std::cout << std::left << "  String №" << std::setfill('0')
              << std::setw(arrayLengthWidth) << std::right << index
              << std::setw(stringsArrayWidth) << std::left << ": "
              << stringsArray[index] << "\n";
}

void printAnswer(std::string firstString, int firstStringWidth) {
  std::cout << std::setfill(' ') << std::setw(firstStringWidth) << std::left
            << firstString << "\n";
}

void inputVar(std::string title, int *inputNumber, int titleWidth,
              int minNumber, int maxNumber) {

  bool flag = true;
  while (flag) {
    std::cout << std::setfill(' ') << std::setw(titleWidth) << std::left
              << title << ": ";
    if (std::cin >> *inputNumber && *inputNumber > minNumber &&
        *inputNumber < maxNumber) {
      flag = false;
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    } else {
      std::cout << "Try again.\n";
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
  }
}

void inputVar(std::string title, std::string *inputString, int titleWidth) {
  std::cout << std::setfill(' ') << std::setw(titleWidth) << std::left << title
            << ": ";
  std::getline(std::cin, *inputString);
}

void inputVar(std::string titleStringsArray, std::string titleEachString,
              std::string *inputStrings, int arrayLength, int maxArrayLength,
              int titleWidth) {

  int arrayLengthWidth = 0;
  int maxArrayLengthTemp = maxArrayLength;
  while (maxArrayLengthTemp > 0) {
    maxArrayLengthTemp /= 10;
    arrayLengthWidth++;
  }

  std::cout << std::setfill(' ') << std::setw(titleWidth) << std::left
            << titleStringsArray << ":\n";
  for (int index = 0; index < arrayLength; index++) {
    std::cout << std::setfill(' ')
              << std::setw(titleWidth > 4 ? titleWidth - 4 : 0) << std::left
              << titleEachString << " №" << std::setfill('0')
              << std::setw(arrayLengthWidth) << std::right << index << ": ";
    std::getline(std::cin, inputStrings[index]);
  }
}