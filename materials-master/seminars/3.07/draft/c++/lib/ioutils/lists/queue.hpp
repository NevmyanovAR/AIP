/**
 * @file queue.hpp
 * @brief Реализация очереди (FIFO) на основе односвязного списка.
 *
 * Этот заголовочный файл содержит структуру и набор функций для работы с
 * очередью (First In, First Out), реализованной на основе односвязного списка.
 * Поддерживаются стандартные операции: добавление (enqueue), извлечение
 * (dequeue), просмотр первого элемента, проверка на пустоту, ввод с консоли и
 * вывод.
 *
 * Используется структура IntSingleNode из node.hpp. Все операции выполняются за
 * O(1), за исключением вывода (O(n)).
 *
 * Пример использования:
 * @code
 * Queue q;
 * listInit(q);
 * listPush(q, 10);
 * listPush(q, 20);
 * std::cout << listPeek(q) << "\n"; // 10
 * listPop(q);
 * listPrint("Queue", q);
 * listClear(q);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-19
 * @version 1.0
 * @copyright MIT License
 *
 * @see node.hpp
 */

#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "node.hpp"
#include "../core/format.hpp"
#include "../core/utils.hpp"
#include <iostream>
#include <stdexcept>

/**
 * @struct Queue
 * @brief Структура, представляющая очередь на основе односвязного списка.
 *
 * Очередь реализована по принципу FIFO (First In, First Out).
 * - `front` указывает на первый элемент (голову), который будет извлечен.
 * - `rear` указывает на последний элемент (хвост), куда добавляются новые
 * данные.
 *
 * При создании очередь должна быть инициализирована функцией listInit().
 */
struct Queue {
  IntSingleNode
      *front; ///< Указатель на первый элемент очереди (для извлечения)
  IntSingleNode
      *rear; ///< Указатель на последний элемент очереди (для добавления)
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
 * Для пустой очереди выбрасывает std::out_of_range.
 *
 * @param q Константная ссылка на очередь.
 * @return Значение первого элемента.
 * @throws std::out_of_range если очередь пуста.
 */
int listPeek(const Queue &q);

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
 * @param format Формат ввода массива целых чисел.
 */
void listInput(const std::string &title, Queue &q, std::istream &sin = std::cin,
               std::ostream &sout = std::cout,
               IntArrayInputFormat format = defaultIntArrayInputFormat());

/**
 * @brief Выводит содержимое очереди.
 *
 * Печатает все элементы очереди слева направо (от front к rear).
 * Не изменяет состояние очереди.
 *
 * @param title Заголовок для вывода (например, "Your queue").
 * @param q Константная ссылка на очередь.
 * @param sout Выходной поток (по умолчанию std::cout).
 * @param format Формат вывода массива целых чисел.
 */
void listPrint(const std::string &title, const Queue &q,
               std::ostream &sout = std::cout,
               IntArrayOutputFormat format = defaultIntArrayOutputFormat());

/**
 * @brief Очищает очередь, освобождая всю выделенную память.
 *
 * Удаляет все узлы из очереди и устанавливает front и rear в nullptr.
 *
 * @param q Ссылка на очередь.
 */
void listClear(Queue &q);

#endif // QUEUE_HPP