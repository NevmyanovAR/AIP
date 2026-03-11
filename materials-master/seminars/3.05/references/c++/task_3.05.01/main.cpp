/**
 * @file main.cpp
 * @brief Программа для обработки строки: замена конструкций вида "{буквы}" на
 * точки.
 *
 * Данный файл содержит программу, которая считывает строку от пользователя,
 * ищет в ней подстроки вида "{буквы}" и заменяет их на количество точек,
 * равное половине длины последовательности букв (с использованием
 * целочисленного деления). Например: "{abc}" → "." (так как 3 / 2 = 1),
 * "{abcdef}" → "..." (6 / 2 = 3).
 */

#include <iostream>
#include <cctype>
#include <string>
#include "../utils.h"

using namespace std;

/**
 * @brief Преобразует строку, заменяя конструкции вида "{буквы}" на
 * соответствующее количество точек.
 *
 * Функция ищет в строке подстроки, начинающиеся с '{', за которым следуют
 * только буквы, а затем закрывающаяся '}'. Если такая конструкция найдена, она
 * заменяется на количество точек, равное половине длины последовательности букв
 * (целочисленное деление). Например, "{abc}" → "..", так как 3 / 2 = 1 (но в
 * примере может быть опечатка — по логике кода: 3/2=1 точка).
 *
 * @param str Ссылка на строку, которая будет изменена по месту.
 * @return true, если были внесены изменения; false, если строка осталась без
 * изменений.
 */
bool modifeString(string &str) {
  bool isChanged = false;
  int index = 0;

  while (index < str.length()) {
    if (str[index] == '{') {
      int openPos = index;
      int pos = index + 1;
      int letterCount = 0;

      // Подсчет количества букв после '{'
      while (pos < str.length() && isalpha(str[pos])) {
        letterCount++;
        pos++;
      }

      // Проверка, что после букв идет '}'
      if (letterCount > 0 && pos < str.length() && str[pos] == '}') {
        int dotCount = letterCount / 2; // Количество точек для замены
        int totalToRemove =
            letterCount +
            2; // Общее количество удаляемых символов: буквы + '{' + '}'
        int oldLength = str.length();
        int newLength = oldLength - totalToRemove + dotCount;

        // Запись точек на место открывающей скобки и части букв
        for (int i = 0; i < dotCount; i++) {
          str[openPos + i] = '.';
        }

        // Сдвиг оставшейся части строки влево
        int srcPos = pos + 1;
        int destPos = openPos + dotCount;

        while (srcPos < oldLength) {
          str[destPos] = str[srcPos];
          destPos++;
          srcPos++;
        }

        index =
            openPos + dotCount; // Перемещаем указатель после вставленных точек

        isChanged = true;
        str.resize(newLength); // Уменьшаем длину строки
      } else {
        index++;
      }
    } else {
      index++;
    }
  }

  return isChanged;
}

int main() {
  printTitle(3, 5, 1);

  string str;

  inputVar("Enter one string", &str, 25);
  printAnswer("Original string", str, 25);

  if (modifeString(str))
    printAnswer("Changed string", str, 25);
  else
    printAnswer("No changes in the string!");
  return 0;
}
