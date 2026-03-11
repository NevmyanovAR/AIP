/**
 * @file node.hpp
 * @brief Определение узлов одно- и двунаправленных списков для хранения целых
 * чисел.
 *
 * Содержит IntSingleNode (односвязный список) и IntDoubleNode (двусвязный
 * список). IntSingleNode содержит data и next; IntDoubleNode дополнительно
 * содержит prev. Поля data и next имеют одинаковые смещения в обеих структурах.
 *
 * Используются в реализации стека, очереди и других динамических структур
 * данных.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06-02-19
 */

#ifndef NODE_HPP
#define NODE_HPP

/**
 * @struct IntSingleNode
 * @brief Узел односвязного списка для хранения целочисленных значений.
 *
 * Структура представляет собой элемент связного списка, содержащий:
 * - Поле данных (целое число)
 * - Указатель на следующий узел в списке (или nullptr, если это последний узел)
 *
 * Пример использования:
 * @code
 * IntSingleNode* node = new IntSingleNode;
 * node->data = 42;
 * node->next = nullptr;
 * @endcode
 */
struct IntSingleNode {
  int data;            ///< Значение, хранящееся в узле
  IntSingleNode *next; ///< Указатель на следующий узел в списке (или nullptr)
};

/**
 * @struct IntDoubleNode
 * @brief Узел двунаправленного списка для хранения целочисленных значений.
 *
 * Структура представляет собой элемент двусвязного списка, содержащий:
 * - Поле данных (целое число)
 * - Указатель на следующий узел в списке (или nullptr)
 * - Указатель на предыдущий узел в списке (или nullptr)
 *
 * Поля data и next имеют тот же порядок и смещение, что и в IntSingleNode.
 *
 * Пример использования:
 * @code
 * IntDoubleNode* node = new IntDoubleNode;
 * node->data = 42;
 * node->next = node->prev = nullptr;
 * @endcode
 */
struct IntDoubleNode {
  int data;            ///< Значение, хранящееся в узле
  IntDoubleNode *next; ///< Указатель на следующий узел в списке (или nullptr)
  IntDoubleNode *prev; ///< Указатель на предыдущий узел в списке (или nullptr)
};

#endif // NODE_HPP