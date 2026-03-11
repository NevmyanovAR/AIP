/**
 * @file utils.h
 * @brief Заголовочный файл с вспомогательными функциями для вывода и ввода
 * данных в консоль.
 * @author Зунин Владимир Викторович
 * @version 1.0
 * @date 2026-02-06
 * @copyright MIT License
 *
 * Данный файл содержит набор функций для форматированного вывода заголовков,
 * результатов, а также для безопасного ввода данных от пользователя. Функции
 * используют средства библиотеки iostream и manipulators для управления
 * форматом вывода. Предназначены для использования в учебных задачах.
 *
 * @section usage Пример использования
 * @code
 * printTitle(3, 4, 1, 80);
 * printAnswer("Результат", 42, 15, 5, true, '0');
 * int number;
 * inputVar("Введите число", &number, 20);
 * @endcode
 *
 * @section dependencies Зависимости
 * - <string>
 * - <iostream>
 * - <ctype.h>
 * - <iomanip>
 * - <limits>
 */

#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <iostream>
#include <ctype.h>
#include <iomanip>
#include <limits>

/**
 * @brief Выводит заголовок семинара в виде рамки из звездочек.
 * @details Эта функция формирует и выводит на экран заголовок в формате с
 * рамкой из звездочек. Она используется для визуального разделения различных
 * задач в консоли.
 * @param module Номер модуля (целое число).
 * @param seminar Номер семинара (целое число).
 * @param task Номер задачи (целое число).
 * @param lineLength Длина линии заголовка (по умолчанию 80 символов).
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток вывода должен быть доступен.
 * @post Заголовок будет выведен в консоль.
 * @note Если lineLength слишком мал (меньше длины текста), поведение может быть
 * некорректным.
 * @warning Убедитесь, что поток вывода не был закрыт.
 * @see printAnswer(), inputVar()
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку цветного вывода.
 */
void printTitle(int module, int seminar, int task, int lineLength = 80) {
  std::cout << std::setfill('*') << std::setw(lineLength) << ""
            << "\n";
  const int textLength = 22;
  const int spaceLength = (lineLength - textLength);
  std::cout << std::setfill(' ') << std::setw(spaceLength / 2) << std::left
            << "*";

  std::cout << std::right << "Seminar " << std::setw(1) << module << ".";
  std::cout << std::setfill('0') << std::setw(2) << seminar;
  std::cout << ". Task №" << std::setfill('0') << std::setw(2) << task;
  std::cout << std::setfill(' ') << std::setw(spaceLength / 2 + spaceLength % 2)
            << std::right << "*"
            << "\n";
  std::cout << std::setfill('*') << std::setw(lineLength) << ""
            << "\n\n";
}

/**
 * @brief Выводит строку и целое число в форматированном виде.
 * @details Эта функция выводит строку `firstString`, после нее двоеточие и
 * значение `number`. Позволяет настроить ширину полей и символ-заполнитель для
 * числа.
 * @param firstString Первая строка (лево-выровненная).
 * @param number Выводимое целое число.
 * @param stringWidth Ширина поля для первой строки (по умолчанию 0 — без
 * форматирования).
 * @param numberWidth Ширина поля для числа (по умолчанию 0 — без
 * форматирования).
 * @param isNumberFill Если true, применяет символ-заполнитель к числу.
 * @param fillChar Символ-заполнитель для числа (по умолчанию пробел).
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток вывода должен быть доступен.
 * @post Результат будет выведен в консоль.
 * @note При `isNumberFill == false` используется пробел как fillChar вне
 * зависимости от переданного.
 * @warning Убедитесь, что поток вывода не был закрыт.
 * @see printTitle(), printAnswer(std::string, std::string, int, int)
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку вывода с плавающей точкой.
 */
void printAnswer(std::string firstString, int number, int stringWidth = 0,
                 int numberWidth = 0, bool isNumberFill = false,
                 char fillChar = ' ') {
  std::cout << std::setw(stringWidth) << std::setfill(' ') << std::left
            << firstString << ": ";
  if (isNumberFill)
    std::cout << std::setfill(fillChar);

  std::cout << std::setw(numberWidth) << std::right << number
            << std::setfill(' ') << "\n";
}

/**
 * @brief Выводит две строки в форматированном виде.
 * @details Эта функция выводит `firstString`, двоеточие и `secondString`.
 *          Позволяет задать ширину полей для обеих строк.
 * @param firstString Первая строка (лево-выровненная).
 * @param secondString Вторая строка (лево-выровненная).
 * @param firstStringWidth Ширина поля для первой строки.
 * @param secondStringWidth Ширина поля для второй строки.
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток вывода должен быть доступен.
 * @post Результат будет выведен в консоль.
 * @warning Убедитесь, что поток вывода не был закрыт.
 * @see printTitle(), printAnswer(std::string, int, int, int, bool, char)
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку цветного текста.
 */
void printAnswer(std::string firstString, std::string secondString,
                 int firstStringWidth = 0, int secondStringWidth = 0) {
  std::cout << std::setfill(' ') << std::setw(firstStringWidth) << std::left
            << firstString << ": ";
  std::cout << std::setw(secondStringWidth) << std::left << secondString
            << "\n";
}

/**
 * @brief Выводит массив строк в форматированном виде.
 * @details Эта функция выводит `title`, двоеточие и массив строк `stringsArray`
 * с отступом в два пробела.
 * @param title Заголовок (лево-выровненная).
 * @param stringsArray Массив строк (лево-выровненная).
 * @param titleWidth Ширина поля для заголовка.
 * @param stringsArrayWidth Ширина поля для строк из массива.
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток вывода должен быть доступен.
 * @post Результат будет выведен в консоль.
 * @warning Убедитесь, что поток вывода не был закрыт.
 * @see printTitle(), printAnswer(std::string, int, int, int, bool, char)
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-11
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку цветного текста.
 */
void printAnswer(std::string title, std::string stringsArray[], int arrayLength,
                 int titleWidth = 0, int stringsArrayWidth = 0) {
  int arrayLengthWidth = 0;
  int maxArrayLengthTemp = arrayLength;
  while (maxArrayLengthTemp > 0) {
    maxArrayLengthTemp /= 10;
    arrayLengthWidth++;
  }
  std::cout << std::left << title << ":\n";
  for (int index = 0; index < arrayLength; index++)
    std::cout << std::left << "  String №"
              << std::setfill('0') << std::setw(arrayLengthWidth) << std::right
              << index << std::setw(stringsArrayWidth) << std::left << ": "
              << stringsArray[index] << "\n";
}

/**
 * @brief Выводит одну строку с возможностью форматирования ширины.
 * @details Эта функция выводит строку `firstString`, например, как заголовок
 * результата.
 * @param firstString Строка для вывода.
 * @param firstStringWidth Ширина поля (по умолчанию 0 — без форматирования).
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток вывода должен быть доступен.
 * @post Строка будет выведена в консоль.
 * @warning Убедитесь, что поток вывода не был закрыт.
 * @see printTitle()
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку автоматического переноса строк.
 */
void printAnswer(std::string firstString, int firstStringWidth = 0) {
  std::cout << std::setfill(' ') << std::setw(firstStringWidth) << std::left
            << firstString << "\n";
}

/**
 * @brief Безопасный ввод целого числа от пользователя.
 * @details Эта функция выводит приглашение `title`, затем ожидает ввод числа.
 *          При некорректном вводе (не число) — выводит "Try again." и повторяет
 * ввод.
 * @param title Приглашение для ввода.
 * @param inputNumber Указатель на переменную, куда будет записано число.
 * @param titleWidth Ширина поля для приглашения (форматирование).
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток ввода должен быть доступен.
 * @post Переменная по указателю будет содержать введенное число.
 * @note После успешного ввода очищает буфер ввода до конца строки.
 * @warning Предполагается, что `inputNumber` — валидный указатель.
 * @see inputVar(std::string, std::string*, int)
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку ввода с ограничением по диапазону.
 */
void inputVar(std::string title, int *inputNumber, int titleWidth = 0,
              int minNumber = 0, int maxNumber = 100) {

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

/**
 * @brief Ввод строки от пользователя (с пробелами).
 * @details Эта функция выводит приглашение `title`, затем считывает строку
 * целиком (включая пробелы) с помощью `getline`.
 * @param title Приглашение для ввода.
 * @param inputString Указатель на строку, куда будет записан результат.
 * @param titleWidth Ширина поля для приглашения (форматирование).
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток ввода должен быть доступен.
 * @post Строка по указателю будет содержать введенный текст.
 * @warning Предполагается, что `inputString` — валидный указатель.
 * @note Использует глобальный объект `cin`, состояние которого может быть
 * изменено ранее.
 * @see inputVar(std::string, int*, int)
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку ограничения длины вводимой строки.
 * @warning Указатель inputStrings переопределяется через оператор `new`,
 * что может привести к утечке памяти, если переданный указатель
 * ранее указывал на выделенную память.
 */
void inputVar(std::string title, std::string *inputString, int titleWidth = 0) {
  std::cout << std::setfill(' ') << std::setw(titleWidth) << std::left << title
            << ": ";
  std::getline(std::cin, *inputString);
}

/**
 * @brief Ввод массива строк от пользователя (с пробелами).
 * @details Эта функция выводит приглашение `title`, затем считывает массив
 * строк целиком (включая пробелы) с помощью `getline`.
 * @param title Приглашение для ввода.
 * @param inputString Указатель на массив строк, куда будет записан результат.
 * @param titleWidth Ширина поля для приглашения (форматирование).
 * @return void Ничего не возвращает.
 * @throw Нет исключений.
 * @pre Перед вызовом функции поток ввода должен быть доступен.
 * @post Строка по указателю будет содержать введенный текст.
 * @warning Предполагается, что `inputStrings` — валидный указатель.
 * @note Использует глобальный объект `cin`, состояние которого может быть
 * изменено ранее.
 * @see inputVar(std::string, int*, int)
 * @since v1.0
 * @author Зунин Владимир Викторович
 * @date 2026-02-11
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку ограничения длины вводимой строки.
 * @warning Указатель inputStrings переопределяется через оператор `new`,
 * что может привести к утечке памяти, если переданный указатель
 * ранее указывал на выделенную память.
 */
void inputVar(std::string titleStringsArray, std::string titleEachString,
              std::string *inputStrings, int arrayLength,
              int maxArrayLength = 10, int titleWidth = 0) {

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

#endif // UTILS_H