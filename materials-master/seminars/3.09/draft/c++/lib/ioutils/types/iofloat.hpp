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
 * Пример использования:F
 * @code
 * float x;
 * inputVar("Enter number", &x);
 * printAnswer("Result", x);
 *
 * int n;
 * float arr[10];
 * inputVar("Enter array", &n, &(arr[0]));
 * printAnswer("Array", n, &(arr[0]));
 *
 * int r, c;
 * float matrix[100];
 * inputVar("Enter matrix", &r, &c, &(matrix[0][0]));
 * printAnswer("Matrix", r, c, &(matrix[0][0]));
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 */

#ifndef IOFLOAT_HPP
#define IOFLOAT_HPP

#include <string>
#include "core/format.hpp"
#include "core/utils.hpp"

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
 * @param format Формат ввода (ширина заголовка, минимальное и максимальное значение).
 */
void inputVar(const std::string& title, float* value,
              std::istream& sin = std::cin, std::ostream& sout = std::cout,
              const FloatInputFormat format = defaultFloatInputFormat());

/**
 * @brief Ввод одномерного массива вещественных чисел.
 *
 * Сначала запрашивает размер массива, затем считывает каждый элемент.
 * Размер может быть ограничен через `format.maxSize`.
 *
 * @param title Заголовок блока ввода (например, "Enter temperatures").
 * @param size Указатель на переменную, хранящую размер массива.
 *             Может быть изменена пользователем.
 * @param value Указатель на начало массива (float[]), куда будут записаны значения.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода массива (ширина заголовка, ограничения, диапазон значений).
 */
void inputVar(
    const std::string& title, int* size, float* value,
    std::istream& sin = std::cin, std::ostream& sout = std::cout,
    const FloatArrayInputFormat format = defaultFloatArrayInputFormat());

/**
 * @brief Ввод двумерного массива (матрицы) вещественных чисел.
 *
 * Сначала запрашивает количество строк и столбцов, затем считывает
 * элементы построчно. Общее количество элементов: rows × cols.
 *
 * @param title Заголовок ввода (например, "Enter matrix").
 * @param rows Указатель на количество строк. Может быть изменено.
 * @param cols Указатель на количество столбцов. Может быть изменено.
 * @param value Указатель на начало массива (float[]), где данные хранятся в row-major порядке.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода матрицы (ограничения размера, диапазон значений).
 */
void inputVar(
    const std::string& title, int* rows, int* cols, float* value,
    std::istream& sin = std::cin, std::ostream& sout = std::cout,
    const FloatMatrixInputFormat format = defaultFloatMatrixInputFormat());

/**
 * @brief Вывод одного вещественного числа.
 *
 * Печатает значение в виде "Заголовок: значение" с выравниванием и форматированием,
 * заданными в параметре format. Поддерживает фиксированную точность (std::fixed).
 *
 * @param title Заголовок (например, "Result").
 * @param value Значение для вывода.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода (ширина метки, поля, точность, fixed, перенос).
 */
void printAnswer(const std::string& title, const float value,
                 std::ostream& sout = std::cout,
                 const FloatOutputFormat format = defaultFloatOutputFormat());

/**
 * @brief Вывод одномерного массива вещественных чисел.
 *
 * Печатает все элементы массива в одной строке, разделяя пробелами.
 * Каждый элемент форматируется согласно настройкам точности и ширины.
 *
 * @param title Заголовок перед массивом (например, "Your data").
 * @param size Количество элементов в массиве.
 * @param value Указатель на начало массива (const float[]).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода массива (точность, ширина, fixed, перенос).
 */
void printAnswer(
    const std::string& title, const int size, const float* value,
    std::ostream& sout = std::cout,
    const FloatArrayOutputFormat format = defaultFloatArrayOutputFormat());

/**
 * @brief Вывод двумерного массива (матрицы) вещественных чисел.
 *
 * Печатает матрицу построчно, каждый элемент форматируется согласно настройкам.
 * Каждая строка матрицы выводится на отдельной строке.
 *
 * @param title Заголовок перед матрицей (например, "Your matrix").
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 * @param value Указатель на начало массива (const float[]), данные в row-major порядке.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода матрицы (точность, ширина, fixed, перенос).
 */
void printAnswer(
    const std::string& title, const int rows, const int cols,
    const float* value, std::ostream& sout = std::cout,
    const FloatMatrixOutputFormat format = defaultFloatMatrixOutputFormat());

#endif // IOFLOAT_HPP