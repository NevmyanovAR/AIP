/**
 * @file iofloat.hpp
 * @brief Утилиты для форматированного ввода и вывода чисел с плавающей запятой.
 *
 * Этот заголовочный файл предоставляет набор функций для:
 * - Ввода скалярных значений, массивов и матриц вещественных чисел (float);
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
 * float x;
 * inputVar("Enter number", &x);
 * printAnswer("Result", x);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-19
 */

#ifndef IOFLOAT_HPP
#define IOFLOAT_HPP

#include <string>
#include "../core/format.hpp"
#include "../core/utils.hpp"

/**
 * @brief Ввод одного вещественного числа.
 *
 * Отображает приглашение с заданным заголовком и считывает значение типа float,
 * проверяя его на попадание в диапазон [minValue, maxValue].
 *
 * @param title Текст приглашения (например, "Enter temperature").
 * @param value Указатель на переменную, куда будет сохранено значение.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода (ширина заголовка, минимальное и максимальное
 * значение).
 */
void inputVar(const std::string &title, float *value,
              std::istream &sin = std::cin, std::ostream &sout = std::cout,
              const FloatInputFormat format = defaultFloatInputFormat());

/**
 * @brief Вывод одного вещественного числа.
 *
 * Печатает значение в виде "Заголовок: значение" с выравниванием и
 * форматированием, заданными в параметре format. Поддерживает фиксированную
 * точность (std::fixed).
 *
 * @param title Заголовок (например, "Result").
 * @param value Значение для вывода.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода (ширина метки, поля, точность, fixed, перенос).
 */
void printAnswer(const std::string &title, const float value,
                 std::ostream &sout = std::cout,
                 const FloatOutputFormat format = defaultFloatOutputFormat());

#endif // IOFLOAT_HPP