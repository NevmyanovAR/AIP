/**
 * @file utils.hpp
 * @brief Вспомогательные функции и стандартные форматы для ввода/вывода.
 *
 * Данный заголовочный файл предоставляет утилиты для форматированного вывода
 * (например, заголовков заданий), определения ширины чисел, а также функции,
 * возвращающие типовые форматы ввода и вывода для скалярных значений, массивов
 * и матриц целых и вещественных чисел, а также строк.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 */

#ifndef UTILS_HPP
#define UTILS_HPP

#include "core/format.hpp"
#include <ostream>

const int defaultTitleWidth = 30;
const int defaultLineWidth = 80;

/**
 * @brief Выводит заголовок семинара в виде рамки из звездочек.
 * @details Эта функция формирует и выводит на экран заголовок в формате с
 * рамкой из звездочек. Она используется для визуального разделения различных
 * задач в консоли.
 * @param module Номер модуля.
 * @param seminar Номер семинара.
 * @param task Номер задачи.
 * @param subtask Номер подзадачи (по умолчанию -1 — не отображается).
 * @param sout Поток вывода (по умолчанию std::cout).
 * @return void Ничего не возвращает.
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку цветного вывода.
 */
void printTitle(const int module, const int seminar, const int task,
                const int subtask = -1, std::ostream &sout = std::cout);

/**
 * @brief Выводит сообщение с ограничением длины строки.
 * @details Эта функция формирует и выводит на экран строку с ограничением длины
 * строки.
 * @param message Сообщение для вывода.
 * @param sout Поток вывода (по умолчанию std::cout).
 * @return void Ничего не возвращает.
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку цветного вывода.
 */
void printMessage(const std::string &message, std::ostream &sout = std::cout);

/**
 * @brief Возвращает количество символов в десятичной записи числа.
 * @param n Целое число (учитывается знак для отрицательных).
 * @return Ширина числа в символах (для 0 возвращается 1).
 */
int getNumberWidth(int n);

/** @brief Формат ввода по умолчанию для одного целого. */
IntInputFormat defaultIntInputFormat();
/** @brief Формат вывода по умолчанию для одного целого. */
IntOutputFormat defaultIntOutputFormat();
/** @brief Формат ввода по умолчанию для массива целых. */
IntArrayInputFormat defaultIntArrayInputFormat();
/** @brief Формат вывода по умолчанию для массива целых. */
IntArrayOutputFormat defaultIntArrayOutputFormat();
/** @brief Формат ввода по умолчанию для матрицы целых. */
IntMatrixInputFormat defaultIntMatrixInputFormat();
/** @brief Формат вывода по умолчанию для матрицы целых. */
IntMatrixOutputFormat defaultIntMatrixOutputFormat();
/** @brief Формат ввода по умолчанию для одного вещественного. */
FloatInputFormat defaultFloatInputFormat();
/** @brief Формат вывода по умолчанию для одного вещественного. */
FloatOutputFormat defaultFloatOutputFormat();
/** @brief Формат ввода по умолчанию для массива вещественных. */
FloatArrayInputFormat defaultFloatArrayInputFormat();
/** @brief Формат вывода по умолчанию для массива вещественных. */
FloatArrayOutputFormat defaultFloatArrayOutputFormat();
/** @brief Формат ввода по умолчанию для матрицы вещественных. */
FloatMatrixInputFormat defaultFloatMatrixInputFormat();
/** @brief Формат вывода по умолчанию для матрицы вещественных. */
FloatMatrixOutputFormat defaultFloatMatrixOutputFormat();
/** @brief Формат ввода по умолчанию для одной строки. */
StringInputFormat defaultStringInputFormat();
/** @brief Формат вывода по умолчанию для одной строки. */
StringOutputFormat defaultStringOutputFormat();
/** @brief Формат ввода по умолчанию для массива строк. */
StringArrayInputFormat defaultStringArrayInputFormat();
/** @brief Формат вывода по умолчанию для массива строк. */
StringArrayOutputFormat defaultStringArrayOutputFormat();

#endif // UTILS_HPP