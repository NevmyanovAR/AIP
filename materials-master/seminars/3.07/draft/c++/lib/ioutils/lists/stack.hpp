/**
 * @file stack.hpp
 * @brief Реализация стека (LIFO) на основе односвязного списка.
 *
 * Этот заголовочный файл содержит структуру и набор функций для работы со
 * стеком (Last In, First Out), реализованным на основе односвязного списка.
 * Поддерживаются стандартные операции: добавление (push), извлечение (pop),
 * просмотр верхнего элемента, проверка на пустоту, ввод с консоли и вывод.
 *
 * Используется структура IntSingleNode из node.hpp. Все операции выполняются за
 * O(1), за исключением вывода (O(n)).
 *
 * Пример использования:
 * @code
 * Stack s;
 * listInit(s);
 * listPush(s, 10);
 * listPush(s, 20);
 * std::cout << listPeek(s) << "\n"; // 20
 * listPop(s);
 * listPrint("Stack", s);
 * listClear(s);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-19
 * @version 1.0
 * @copyright MIT License
 *
 * @see node.hpp
 */

#ifndef STACK_HPP
#define STACK_HPP

#include "node.hpp"
#include "../core/format.hpp"
#include "../core/utils.hpp"
#include <iostream>
#include <stdexcept>

/**
 * @struct Stack
 * @brief Структура, представляющая стек на основе односвязного списка.
 *
 * Стек реализован по принципу LIFO (Last In, First Out).
 * - `top` указывает на вершину стека — последний добавленный элемент,
 *   который будет извлечен следующим.
 *
 * При создании стек должен быть инициализирован функцией listInit().
 */
struct Stack {
  IntSingleNode
      *top; ///< Указатель на вершину стека (последний добавленный элемент)
};

/**
 * @brief Инициализирует пустой стек.
 *
 * Устанавливает указатель top в nullptr.
 *
 * @param s Ссылка на стек, который нужно инициализировать.
 */
void listInit(Stack &s);

/**
 * @brief Добавляет элемент на вершину стека (push).
 *
 * Создает новый узел с заданным значением и помещает его на вершину стека.
 * Обновляет указатель top.
 *
 * @param s Ссылка на стек.
 * @param value Значение, которое нужно добавить.
 */
void listPush(Stack &s, int value);

/**
 * @brief Удаляет элемент с вершины стека (pop).
 *
 * Освобождает память под верхним узлом и перемещает указатель top на следующий.
 * Если стек пуст, поведение не определено (должно проверяться через listEmpty).
 *
 * @param s Ссылка на стек.
 */
void listPop(Stack &s);

/**
 * @brief Возвращает значение верхнего элемента без его удаления.
 *
 * Позволяет просмотреть элемент, который будет извлечен следующим.
 * Для пустого стека выбрасывает std::out_of_range.
 *
 * @param s Константная ссылка на стек.
 * @return Значение верхнего элемента.
 * @throws std::out_of_range если стек пуст.
 */
int listPeek(const Stack &s);

/**
 * @brief Проверяет, пуст ли стек.
 *
 * @param s Константная ссылка на стек.
 * @return true, если стек пуст (top == nullptr), иначе false.
 */
bool listEmpty(const Stack &s);

/**
 * @brief Вводит элементы в стек с консоли.
 *
 * Запрашивает у пользователя количество элементов, затем считывает их по одному
 * и добавляет в стек. Последний введенный элемент окажется на вершине.
 * Использует форматированный ввод.
 *
 * @param title Текст приглашения (например, "Enter stack").
 * @param s Ссылка на стек, в который будут добавлены элементы.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат ввода массива целых чисел.
 */
void listInput(const std::string &title, Stack &s, std::istream &sin = std::cin,
               std::ostream &sout = std::cout,
               IntArrayInputFormat format = defaultIntArrayInputFormat());

/**
 * @brief Выводит содержимое стека.
 *
 * Печатает элементы стека в порядке добавления (от первого к последнему),
 * то есть от дна к вершине. Не изменяет состояние стека.
 *
 * @param title Заголовок для вывода (например, "Your stack").
 * @param s Константная ссылка на стек.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода массива целых чисел.
 */
void listPrint(const std::string &title, const Stack &s,
               std::ostream &sout = std::cout,
               IntArrayOutputFormat format = defaultIntArrayOutputFormat());

/**
 * @brief Очищает стек, освобождая всю выделенную память.
 *
 * Удаляет все узлы из стека и устанавливает top в nullptr.
 *
 * @param s Ссылка на стек.
 */
void listClear(Stack &s);

#endif // STACK_HPP