/**
 * @file stack.hpp
 * @brief Реализация стека (LIFO) на основе одно- или двунаправленного списка.
 *
 * Этот заголовочный файл содержит структуру и набор функций для работы со
 * стеком (Last In, First Out). Поддерживаются варианты: однонаправленный
 * (IntSingleNode), двунаправленный (IntDoubleNode), циклический и
 * нециклический. Поддерживаются стандартные операции: добавление (push),
 * извлечение (pop), просмотр верхнего элемента, проверка на пустоту, ввод с
 * консоли и вывод.
 *
 * Используются IntSingleNode или IntDoubleNode из node.hpp (по флагу bidir).
 * Все операции выполняются за O(1), за исключением вывода (O(n)).
 *
 * Пример использования:
 * @code
 * Stack s;
 * listInit(s);
 * listPush(s, 10);
 * listPush(s, 20);
 * if (auto v = listPeek(s)) std::cout << *v << "\n"; // 20
 * listPop(s);
 * listPrint("Stack", s);
 * listClear(s);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 * @version 1.0
 * @copyright MIT License
 *
 * @see node.hpp
 */

#ifndef STACK_HPP
#define STACK_HPP

#include "lists/node.hpp"
#include "core/format.hpp"
#include "core/utils.hpp"
#include <iostream>
#include <optional>

/**
 * @struct Stack
 * @brief Структура стека на основе одно- или двунаправленного списка.
 *
 * Стек реализован по принципу LIFO (Last In, First Out).
 * - `top` указывает на вершину стека — последний добавленный элемент.
 * - `bottom` используется в циклическом варианте.
 * - `bidir` = true: используются IntDoubleNode (prev/next).
 * - `bidir` = false: используются IntSingleNode (только next).
 *
 * Указатели имеют тип void* для единого интерфейса; внутренняя логика
 * выбирает IntSingleNode или IntDoubleNode по флагу bidir.
 */
struct Stack {
  void *top; ///< Указатель на вершину (IntSingleNode* или IntDoubleNode*)
  void *bottom; ///< Указатель на дно (для циклического варианта)
  bool cycled;  ///< Циклический список
  bool bidir;   ///< Двунаправленный (IntDoubleNode)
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
 * При пустом стеке возвращает std::nullopt (результат отсутствует).
 *
 * @param s Константная ссылка на стек.
 * @return std::optional с значением вершины или std::nullopt, если стек пуст.
 */
std::optional<int> listPeek(const Stack &s);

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
 */
void listInput(const std::string &title, Stack &s, std::istream &sin = std::cin,
               std::ostream &sout = std::cout);

/**
 * @brief Выводит содержимое стека.
 *
 * Печатает элементы стека в порядке добавления (от первого к последнему),
 * то есть от дна к вершине. Не изменяет состояние стека.
 *
 * @param title Заголовок для вывода (например, "Your stack").
 * @param s Константная ссылка на стек.
 * @param sout Выходной поток (по умолчанию std::cout).
 */
void listPrint(const std::string &title, const Stack &s,
               std::ostream &sout = std::cout);

/**
 * @brief Очищает стек, освобождая всю выделенную память.
 *
 * Удаляет все узлы из стека и устанавливает top в nullptr.
 *
 * @param s Ссылка на стек.
 */
void listClear(Stack &s);

#endif // STACK_HPP