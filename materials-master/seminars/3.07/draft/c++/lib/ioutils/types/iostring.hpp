/**
 * @file iostring.hpp
 * @brief Утилиты для форматированного ввода и вывода строк.
 *
 * Этот заголовочный файл предоставляет функции для:
 * - Ввода одной строки или массива строк с консоли;
 * - Форматированного вывода строк и массивов строк;
 * - Поддержки настраиваемых параметров ширины, выравнивания и оформления
 *   через структуры форматирования.
 *
 * Все функции используют параметры из core/format.hpp, что обеспечивает
 * единообразие стиля вывода во всем проекте. Поддерживаются как скалярные
 * строки, так и массивы строк.
 *
 * Пример использования:
 * @code
 * std::string name;
 * inputVar("Enter name", &name);
 * printAnswer("Name", name);
 *
 * int count = 3;
 * std::string texts[3];
 * inputVar("Enter texts", &count, texts);
 * printAnswer("Your texts", count, texts);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-19
 */

#ifndef IOSTRING_HPP
#define IOSTRING_HPP

#include <string>
#include "../core/format.hpp"
#include "../core/utils.hpp"

/**
 * @brief Ввод одной строки с консоли.
 *
 * Отображает приглашение с заданным заголовком и считывает строку
 * (включая пробелы) с помощью std::getline.
 *
 * @param title Текст приглашения (например, "Enter your name").
 * @param value Указатель на строку, куда будет сохранен ввод.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода строки (ширина приглашения).
 */
void inputVar(const std::string &title, std::string *value,
              std::istream &sin = std::cin, std::ostream &sout = std::cout,
              const StringInputFormat format = defaultStringInputFormat());

/**
 * @brief Ввод массива строк с консоли.
 *
 * Сначала запрашивает количество строк (если не задано), затем считывает
 * каждую строку по порядку. Использует форматированный ввод.
 *
 * @param title Заголовок блока ввода (например, "Enter strings").
 * @param size Указатель на количество строк. Может быть изменено.
 * @param value Массив строк (std::string[]), куда будут записаны значения.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода массива строк (ширина заголовка, элемента, макс.
 * размер).
 */
void inputVar(
    const std::string &title, int *size, std::string *value,
    std::istream &sin = std::cin, std::ostream &sout = std::cout,
    const StringArrayInputFormat format = defaultStringArrayInputFormat());

/**
 * @brief Вывод одной строки с форматированием.
 *
 * Печатает строку в виде "Заголовок: значение" с выравниванием и шириной,
 * заданными в формате.
 *
 * @param title Заголовок (например, "Result").
 * @param value Значение строки для вывода.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода строки (ширина метки, поля, перенос строки).
 */
void printAnswer(const std::string &title, const std::string value,
                 std::ostream &sout = std::cout,
                 const StringOutputFormat format = defaultStringOutputFormat());

/**
 * @brief Вывод массива строк с форматированием.
 *
 * Печатает все строки массива с нумерацией и выравниванием.
 * Каждая строка выводится в отдельной строке.
 *
 * @param title Заголовок перед списком (например, "Your data").
 * @param size Количество строк в массиве.
 * @param value Массив строк для вывода.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода массива строк (ширина заголовка, поля, перенос).
 */
void printAnswer(
    const std::string &title, const int size, const std::string *value,
    std::ostream &sout = std::cout,
    const StringArrayOutputFormat format = defaultStringArrayOutputFormat());

#endif // IOSTRING_HPP