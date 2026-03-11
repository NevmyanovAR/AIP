/**
 * @file ioint.hpp
 * @brief Утилиты для форматированного ввода и вывода целых чисел.
 *
 * Этот заголовочный файл предоставляет набор функций для:
 * - Ввода скалярных значений, массивов и матриц целых чисел (int);
 * - Форматированного вывода тех же типов данных;
 * - Поддержки настраиваемого оформления через структуры форматирования
 *   из core/format.hpp.
 *
 * Все функции используют единый стиль именования:
 * - `inputVar()` — для ввода;
 * - `printAnswer()` — для вывода.
 *
 * Поддерживаются одномерные и двумерные данные. Матрицы передаются как
 * одномерный указатель с логической организацией row-major.
 *
 * Пример использования:
 * @code
 * int x;
 * inputVar("Enter number", &x);
 * printAnswer("Result", x);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-19
 */

#ifndef IOINT_HPP
#define IOINT_HPP

#include <string>
#include "../core/format.hpp"
#include "../core/utils.hpp"

/**
 * @brief Ввод одного целого числа.
 *
 * Отображает приглашение с заданным заголовком и считывает значение,
 * проверяя его на попадание в диапазон [minValue, maxValue].
 *
 * @param title Текст приглашения (например, "Enter age").
 * @param value Указатель на переменную, куда будет сохранено значение.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода (ширина заголовка, минимум, максимум).
 */
void inputVar(const std::string &title, int *value,
              std::istream &sin = std::cin, std::ostream &sout = std::cout,
              const IntInputFormat format = defaultIntInputFormat());

/**
 * @brief Вывод одного целого числа.
 *
 * Печатает значение в виде "Заголовок: значение" с выравниванием и
 * форматированием, заданными в параметре format.
 *
 * @param title Заголовок (например, "Result").
 * @param value Значение для вывода.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода (ширина метки, поля, заполнение, перенос).
 */
void printAnswer(const std::string &title, const int value,
                 std::ostream &sout = std::cout,
                 const IntOutputFormat format = defaultIntOutputFormat());

#endif // IOINT_HPP