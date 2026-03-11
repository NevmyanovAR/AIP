#include <Arduino.h>
#include <ctype.h>

const int MAX_LENGTH = 64; ///< Максимальный размер буфера для строки

void printTitle(int module, int seminar, int task, int lineLength = 80);

void printAnswer(const char *label, int number, int labelWidth = 0,
                 int numberWidth = 0, bool fillNumber = false,
                 char fillChar = ' ');

void printAnswer(const char *label, const char *value, int labelWidth = 0,
                 int valueWidth = 0);

void printAnswer(const char *title, char **stringsArray, int arrayLength,
                 int titleWidth = 0, int stringWidth = 0);

void inputVar(const char *prompt, int *n, int promptWidth = 0);

void inputVar(const char *prompt, char *str, size_t maxSize,
              int promptWidth = 0);

void inputVar(const char *titleStringsArray, const char *titleEachString,
              char **inputStrings, int arrayLength, int maxArrayLength = 10,
              int maxStringLen = 25, int titleWidth = 0);