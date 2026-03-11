/**
 * @file format.hpp
 * @brief Утилиты форматированного ввода и вывода для консоли.
 *
 * Этот заголовочный файл предоставляет набор структур и макросов,
 * предназначенных для унификации и упрощения форматированного ввода и вывода
 * данных в учебных C++ проектах. Поддерживаются целые числа, числа с плавающей
 * запятой и строки, включая скалярные значения, массивы и матрицы.
 *
 * Также определяются удобные макросы для работы с <iomanip>.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 */

#ifndef FORMAT_HPP
#define FORMAT_HPP

#include <iomanip>
#include <iostream>
#include <string>

// =============================================================================
// Макросы для упрощения форматирования (аналоги std::setw, std::setfill и др.)
// =============================================================================

/**
 * @def SETW(n)
 * @brief Устанавливает ширину поля вывода.
 * @param n Требуемая ширина поля в символах.
 *
 * Аналог std::setw(n). Используется для выравнивания колонок при выводе.
 */
#define SETW(n) std::setw(n)

/**
 * @def SETFILL(c)
 * @brief Устанавливает символ заполнения пустого пространства.
 * @param c Символ, используемый для заполнения.
 *
 * Аналог std::setfill(c). Применяется вместе с SETW.
 */
#define SETFILL(c) std::setfill(c)

/**
 * @def PREC(n)
 * @brief Устанавливает точность вывода чисел с плавающей запятой.
 * @param n Количество знаков после запятой.
 *
 * Аналог std::setprecision(n).
 */
#define PREC(n) std::setprecision(n)

/**
 * @def FIXED
 * @brief Включает фиксированный формат вывода чисел с плавающей запятой.
 *
 * Аналог std::fixed. Гарантирует, что число будет выведено с фиксированным
 * количеством знаков после запятой (указанным через PREC).
 */
#define FIXED std::fixed

/**
 * @def LEFT
 * @brief Выравнивание текста по левому краю.
 *
 * Аналог std::left. Применяется в потоках вывода.
 */
#define LEFT std::left

/**
 * @def RIGHT
 * @brief Выравнивание текста по правому краю.
 *
 * Аналог std::right. Используется по умолчанию для чисел.
 */
#define RIGHT std::right

// =============================================================================
// Форматы для целочисленных данных
// =============================================================================

/**
 * @struct IntInputFormat
 * @brief Формат ввода одного целого числа.
 *
 * Определяет параметры приглашения и допустимый диапазон значений.
 */
struct IntInputFormat {
  /**
   * @brief Ширина заголовка приглашения (в символах).
   *
   * Используется для выравнивания текста при выводе приглашения на ввод.
   */
  int titleWidth;

  /**
   * @brief Минимально допустимое значение.
   *
   * Ввод будет повторяться, пока пользователь не введет значение >= minValue.
   */
  int minValue;

  /**
   * @brief Максимально допустимое значение.
   *
   * Ввод будет повторяться, пока пользователь не введет значение <= maxValue.
   */
  int maxValue;
};

/**
 * @struct IntOutputFormat
 * @brief Формат вывода одного целого числа.
 *
 * Определяет внешний вид вывода: ширину, выравнивание, заполнение.
 */
struct IntOutputFormat {
  /**
   * @brief Ширина метки (например, "Age").
   */
  int titleWidth;

  /**
   * @brief Ширина поля для значения.
   *
   * Общее количество символов, отводимых под само число.
   */
  int fieldWidth;

  /**
   * @brief Разрешено ли заполнение пустого пространства.
   *
   * Если true, используется символ из fillChar.
   */
  bool fillEnabled;

  /**
   * @brief Символ, используемый для заполнения.
   *
   * Применяется, если fillEnabled == true.
   */
  char fillChar;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

/**
 * @struct IntArrayInputFormat
 * @brief Формат ввода массива целых чисел.
 *
 * Подходит для функций, которые запрашивают несколько значений по одному.
 */
struct IntArrayInputFormat {
  /**
   * @brief Ширина общего заголовка (например, "Enter array:").
   */
  int titleWidth;

  /**
   * @brief Ширина приглашения для каждого элемента (например, "Element [0]").
   */
  int titleEachStringWidth;

  /**
   * @brief Максимальный размер массива (защита от переполнения).
   */
  int maxSize;

  /**
   * @brief Минимальное допустимое значение элемента.
   */
  int minValue;

  /**
   * @brief Максимальное допустимое значение элемента.
   */
  int maxValue;
};

/**
 * @struct IntArrayOutputFormat
 * @brief Формат вывода массива целых чисел.
 */
struct IntArrayOutputFormat {
  /**
   * @brief Ширина заголовка массива.
   */
  int titleWidth;

  /**
   * @brief Ширина поля для каждого элемента.
   */
  int fieldWidth;

  /**
   * @brief Разрешено ли заполнение пустого пространства.
   */
  bool fillEnabled;

  /**
   * @brief Символ заполнения.
   */
  char fillChar;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

/**
 * @struct IntMatrixInputFormat
 * @brief Формат ввода матрицы целых чисел.
 */
struct IntMatrixInputFormat {
  /**
   * @brief Ширина заголовка матрицы.
   */
  int titleWidth;

  /**
   * @brief Ширина приглашения для каждой строки матрицы.
   */
  int titleEachStringWidth;

  /**
   * @brief Максимальное количество строк.
   */
  int maxRows;

  /**
   * @brief Максимальное количество столбцов.
   */
  int maxCols;

  /**
   * @brief Минимальное значение элемента.
   */
  int minValue;

  /**
   * @brief Максимальное значение элемента.
   */
  int maxValue;
};

/**
 * @struct IntMatrixOutputFormat
 * @brief Формат вывода матрицы целых чисел.
 */
struct IntMatrixOutputFormat {
  /**
   * @brief Ширина заголовка матрицы.
   */
  int titleWidth;

  /**
   * @brief Ширина поля для каждого элемента матрицы.
   */
  int fieldWidth;

  /**
   * @brief Разрешено ли заполнение пустого пространства.
   */
  bool fillEnabled;

  /**
   * @brief Символ заполнения.
   */
  char fillChar;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

// =============================================================================
// Форматы для чисел с плавающей запятой
// =============================================================================

/**
 * @struct FloatInputFormat
 * @brief Формат ввода одного вещественного числа.
 */
struct FloatInputFormat {
  /**
   * @brief Ширина заголовка приглашения.
   */
  int titleWidth;

  /**
   * @brief Минимальное допустимое значение.
   */
  float minValue;

  /**
   * @brief Максимальное допустимое значение.
   */
  float maxValue;
};

/**
 * @struct FloatOutputFormat
 * @brief Формат вывода одного вещественного числа.
 */
struct FloatOutputFormat {
  /**
   * @brief Ширина метки.
   */
  int titleWidth;

  /**
   * @brief Ширина поля значения.
   */
  int fieldWidth;

  /**
   * @brief Количество знаков после запятой.
   */
  int precision;

  /**
   * @brief Использовать фиксированный формат (std::fixed).
   */
  bool fixed;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

/**
 * @struct FloatArrayInputFormat
 * @brief Формат ввода массива вещественных чисел.
 */
struct FloatArrayInputFormat {
  /**
   * @brief Ширина заголовка массива.
   */
  int titleWidth;

  /**
   * @brief Ширина приглашения для каждого элемента.
   */
  int titleEachStringWidth;

  /**
   * @brief Максимальный размер массива.
   */
  int maxSize;

  /**
   * @brief Минимальное значение элемента.
   */
  float minValue;

  /**
   * @brief Максимальное значение элемента.
   */
  float maxValue;
};

/**
 * @struct FloatArrayOutputFormat
 * @brief Формат вывода массива вещественных чисел.
 */
struct FloatArrayOutputFormat {
  /**
   * @brief Ширина заголовка.
   */
  int titleWidth;

  /**
   * @brief Ширина поля для каждого элемента.
   */
  int fieldWidth;

  /**
   * @brief Количество знаков после запятой.
   */
  int precision;

  /**
   * @brief Использовать фиксированный формат.
   */
  bool fixed;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

/**
 * @struct FloatMatrixInputFormat
 * @brief Формат ввода матрицы вещественных чисел.
 */
struct FloatMatrixInputFormat {
  /**
   * @brief Ширина заголовка матрицы.
   */
  int titleWidth;

  /**
   * @brief Ширина приглашения для каждой строки.
   */
  int titleEachStringWidth;

  /**
   * @brief Максимальное количество строк.
   */
  int maxRows;

  /**
   * @brief Максимальное количество столбцов.
   */
  int maxCols;

  /**
   * @brief Минимальное значение элемента.
   */
  float minValue;

  /**
   * @brief Максимальное значение элемента.
   */
  float maxValue;
};

/**
 * @struct FloatMatrixOutputFormat
 * @brief Формат вывода матрицы вещественных чисел.
 */
struct FloatMatrixOutputFormat {
  /**
   * @brief Ширина заголовка матрицы.
   */
  int titleWidth;

  /**
   * @brief Ширина поля для каждого элемента.
   */
  int fieldWidth;

  /**
   * @brief Количество знаков после запятой.
   */
  int precision;

  /**
   * @brief Использовать фиксированный формат.
   */
  bool fixed;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

// =============================================================================
// Форматы для строк
// =============================================================================

/**
 * @struct StringInputFormat
 * @brief Формат ввода одной строки.
 */
struct StringInputFormat {
  /**
   * @brief Ширина заголовка приглашения.
   */
  int titleWidth;
};

/**
 * @struct StringOutputFormat
 * @brief Формат вывода одной строки.
 */
struct StringOutputFormat {
  /**
   * @brief Ширина метки (например, "Name").
   */
  int titleWidth;

  /**
   * @brief Ширина поля для самой строки.
   *
   * Определяет, сколько места отводится под текст.
   */
  int fieldWidth;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

/**
 * @struct StringArrayInputFormat
 * @brief Формат ввода массива строк.
 */
struct StringArrayInputFormat {
  /**
   * @brief Ширина заголовка блока ввода.
   */
  int titleWidth;

  /**
   * @brief Ширина приглашения для каждой строки.
   */
  int titleEachStringWidth;

  /**
   * @brief Максимальное количество строк.
   */
  int maxSize;
};

/**
 * @struct StringArrayOutputFormat
 * @brief Формат вывода массива строк.
 */
struct StringArrayOutputFormat {
  /**
   * @brief Ширина заголовка массива.
   */
  int titleWidth;

  /**
   * @brief Ширина поля для каждой строки.
   */
  int fieldWidth;

  /**
   * @brief Разрешен ли переход на новую строку после вывода.
   *
   * Если true, в конце вывода выполняется переход на новую строку.
   */
  bool newLine;
};

#endif // FORMAT_HPP