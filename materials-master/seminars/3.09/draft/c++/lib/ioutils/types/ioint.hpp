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
 *
 * int n;
 * int arr[10];
 * inputVar("Enter array", &n, &(arr[0]));
 * printAnswer("Array", n, &(arr[0]));
 *
 * int r, c;
 * int matrix[10][10];
 * inputVar("Enter matrix", &r, &c, &(matrix[0][0]));
 * printAnswer("Matrix", r, c, &(matrix[0][0]));
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 */

#ifndef IOINT_HPP
#define IOINT_HPP

#include <string>
#include "core/format.hpp"
#include "core/utils.hpp"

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
 * @brief Ввод одномерного массива целых чисел.
 *
 * Сначала запрашивает размер массива, затем считывает каждый элемент.
 * Размер может быть ограничен через `format.maxSize`.
 *
 * @param title Заголовок блока ввода (например, "Enter array").
 * @param size Указатель на переменную, хранящую размер массива.
 *             Может быть изменена, если пользователь введет новое значение.
 * @param value Указатель на начало массива (int[]), куда будут записаны
 * значения.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода массива (ширина заголовка, элемента, ограничения).
 */
void inputVar(const std::string &title, int *size, int *value,
              std::istream &sin = std::cin, std::ostream &sout = std::cout,
              const IntArrayInputFormat format = defaultIntArrayInputFormat());

/**
 * @brief Ввод двумерного массива (матрицы) целых чисел.
 *
 * Сначала запрашивает количество строк и столбцов, затем считывает
 * элементы построчно. Общее количество элементов: rows × cols.
 *
 * @param title Заголовок ввода (например, "Enter matrix").
 * @param rows Указатель на количество строк. Может быть изменено.
 * @param cols Указатель на количество столбцов. Может быть изменено.
 * @param value Указатель на начало массива (int[]), где данные хранятся в
 * row-major порядке.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода матрицы (ограничения размера, диапазон значений).
 */
void inputVar(
    const std::string &title, int *rows, int *cols, int *value,
    std::istream &sin = std::cin, std::ostream &sout = std::cout,
    const IntMatrixInputFormat format = defaultIntMatrixInputFormat());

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

/**
 * @brief Вывод одномерного массива целых чисел.
 *
 * Печатает все элементы массива в одной строке, разделяя пробелами.
 * Применяет форматирование ширины и заполнения для каждого элемента.
 *
 * @param title Заголовок перед массивом (например, "Your array").
 * @param size Количество элементов в массиве.
 * @param value Указатель на начало массива (const int[]).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода массива (ширина, заполнение, перенос).
 */
void printAnswer(
    const std::string &title, const int size, const int *value,
    std::ostream &sout = std::cout,
    const IntArrayOutputFormat format = defaultIntArrayOutputFormat());

/**
 * @brief Вывод двумерного массива (матрицы) целых чисел.
 *
 * Печатает матрицу построчно, каждый элемент форматируется согласно настройкам.
 * Каждая строка матрицы выводится на отдельной строке.
 *
 * @param title Заголовок перед матрицей (например, "Your matrix").
 * @param rows Количество строк.
 * @param cols Количество столбцов.
 * @param value Указатель на начало массива (const int[]), данные в row-major
 * порядке.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода матрицы (ширина, заполнение, перенос).
 */
void printAnswer(
    const std::string &title, const int rows, const int cols, const int *value,
    std::ostream &sout = std::cout,
    const IntMatrixOutputFormat format = defaultIntMatrixOutputFormat());

#endif // IOINT_HPP