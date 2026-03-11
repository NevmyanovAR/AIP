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
 * @date 2026-02-19
 */

#ifndef UTILS_HPP
#define UTILS_HPP

#include "format.hpp"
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
 * @date 2026-02-06
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку цветного вывода.
 */
void printTitle(const int module, const int seminar, const int task,
                const int subtask = -1, std::ostream &sout = std::cout);

/**
 * @brief Выводит сообщение с ограничение в виде длины строки.
 * @details Эта функция формирует и выводит на экран строку с ограничением длины
 * строки.
 * @param message Сообщение для вывода.
 * @param sout Поток вывода (по умолчанию std::cout).
 * @return void Ничего не возвращает.
 * @author Зунин Владимир Викторович
 * @date 2026-02-19
 * @bug Нет известных ошибок.
 * @todo Добавить поддержку цветного вывода.
 */
void printMessage(const std::string &message, std::ostream &sout = std::cout);

// Ширина числа
int getNumberWidth(int n);

IntInputFormat defaultIntInputFormat();
IntOutputFormat defaultIntOutputFormat();
IntArrayInputFormat defaultIntArrayInputFormat();
IntArrayOutputFormat defaultIntArrayOutputFormat();
IntMatrixInputFormat defaultIntMatrixInputFormat();
IntMatrixOutputFormat defaultIntMatrixOutputFormat();
FloatInputFormat defaultFloatInputFormat();
FloatOutputFormat defaultFloatOutputFormat();
FloatArrayInputFormat defaultFloatArrayInputFormat();
FloatArrayOutputFormat defaultFloatArrayOutputFormat();
FloatMatrixInputFormat defaultFloatMatrixInputFormat();
FloatMatrixOutputFormat defaultFloatMatrixOutputFormat();
StringInputFormat defaultStringInputFormat();
StringOutputFormat defaultStringOutputFormat();
StringArrayInputFormat defaultStringArrayInputFormat();
StringArrayOutputFormat defaultStringArrayOutputFormat();

#endif // UTILS_HPP