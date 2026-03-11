/**
 * @file queue.hpp
 * @brief Реализация очереди (FIFO) на основе одно- или двунаправленного списка.
 *
 * Этот заголовочный файл содержит структуру и набор функций для работы с
 * очередью (First In, First Out). Поддерживаются варианты: однонаправленный
 * (IntSingleNode), двунаправленный (IntDoubleNode), циклический и
 * нециклический. Поддерживаются стандартные операции: добавление (enqueue),
 * извлечение (dequeue), просмотр первого элемента, проверка на пустоту, ввод с
 * консоли и вывод.
 *
 * Используются IntSingleNode или IntDoubleNode из node.hpp (по флагу bidir).
 * Все операции выполняются за O(1), за исключением вывода (O(n)).
 *
 * Пример использования:
 * @code
 * Queue q;
 * listInit(q);
 * listPush(q, 10);
 * listPush(q, 20);
 * if (auto v = listPeek(q)) std::cout << *v << "\n"; // 10
 * listPop(q);
 * listPrint("Queue", q);
 * listClear(q);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 * @version 1.0
 * @copyright MIT License
 *
 * @see node.hpp
 */

#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "lists/node.hpp"
#include "core/format.hpp"
#include "core/utils.hpp"
#include <iostream>
#include <optional>

/**
 * @struct Queue
 * @brief Структура очереди на основе одно- или двунаправленного списка.
 *
 * Очередь реализована по принципу FIFO (First In, First Out).
 * - `front` указывает на первый элемент (голову), который будет извлечен.
 * - `rear` указывает на последний элемент (хвост), куда добавляются данные.
 * - `bidir` = true: используются IntDoubleNode (prev/next).
 * - `bidir` = false: используются IntSingleNode (только next).
 *
 * Указатели имеют тип void* для единого интерфейса.
 */
struct Queue {
  void *front; ///< Указатель на первый элемент (для извлечения)
  void *rear; ///< Указатель на последний элемент (для добавления)
  bool cycled; ///< Циклический список
  bool bidir;  ///< Двунаправленный (IntDoubleNode)
};

/**
 * @brief Инициализирует пустую очередь.
 *
 * Устанавливает указатели front и rear в nullptr.
 *
 * @param q Ссылка на очередь, которую нужно инициализировать.
 */
void listInit(Queue &q);

/**
 * @brief Добавляет элемент в конец очереди (enqueue).
 *
 * Создает новый узел с заданным значением и добавляет его в конец очереди.
 * Обновляет указатель rear. Если очередь была пустой, также обновляет front.
 *
 * @param q Ссылка на очередь.
 * @param value Значение, которое нужно добавить.
 */
void listPush(Queue &q, int value);

/**
 * @brief Удаляет первый элемент из очереди (dequeue).
 *
 * Освобождает память под первым узлом и перемещает указатель front на
 * следующий. Если очередь пуста, поведение не определено (должно проверяться
 * через listEmpty).
 *
 * @param q Ссылка на очередь.
 */
void listPop(Queue &q);

/**
 * @brief Возвращает значение первого элемента без его удаления.
 *
 * Позволяет просмотреть элемент, который будет извлечен следующим.
 * При пустой очереди возвращает std::nullopt (результат отсутствует).
 *
 * @param q Константная ссылка на очередь.
 * @return std::optional с значением первого элемента или std::nullopt, если
 * очередь пуста.
 */
std::optional<int> listPeek(const Queue &q);

/**
 * @brief Проверяет, пуста ли очередь.
 *
 * @param q Константная ссылка на очередь.
 * @return true, если очередь пуста (front == nullptr), иначе false.
 */
bool listEmpty(const Queue &q);

/**
 * @brief Вводит элементы в очередь с консоли.
 *
 * Запрашивает у пользователя количество элементов, затем считывает их по одному
 * и добавляет в очередь. Использует форматированный ввод.
 *
 * @param title Текст приглашения (например, "Enter queue").
 * @param q Ссылка на очередь, в которую будут добавлены элементы.
 * @param sin Входной поток (по умолчанию std::cin).
 * @param sout Выходной поток (по умолчанию std::cout).
 */
void listInput(const std::string &title, Queue &q, std::istream &sin = std::cin,
               std::ostream &sout = std::cout);

/**
 * @brief Выводит содержимое очереди.
 *
 * Печатает все элементы очереди слева направо (от front к rear).
 * Не изменяет состояние очереди.
 *
 * @param title Заголовок для вывода (например, "Your queue").
 * @param q Константная ссылка на очередь.
 * @param sout Выходной поток (по умолчанию std::cout).
 */
void listPrint(const std::string &title, const Queue &q,
               std::ostream &sout = std::cout);

/**
 * @brief Очищает очередь, освобождая всю выделенную память.
 *
 * Удаляет все узлы из очереди и устанавливает front и rear в nullptr.
 *
 * @param q Ссылка на очередь.
 */
void listClear(Queue &q);

#endif // QUEUE_HPP