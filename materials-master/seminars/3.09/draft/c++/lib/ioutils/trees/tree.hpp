/**
 * @file tree.hpp
 * @brief Бинарное дерево поиска (БДП): узел с ключом int и основные операции.
 *
 * Заголовок предоставляет:
 * - Структуру узла BstNode (ключ, левый и правый потомки);
 * - Вставку ключа с опцией разрешения дубликатов;
 * - Обходы in-order, pre-order, post-order с записью в переданный массив;
 * - Поиск ключа, подсчет размера и высоты дерева, освобождение памяти.
 *
 * Реализация не использует шаблоны и контейнеры STL; обходы записывают ключи
 * в массив, выделенный вызывающим кодом (см. параметры maxSize и outCount).
 *
 * Пример использования:
 * @code
 * Node* root = nullptr;
 * root = insert(root, 5);
 * root = insert(root, 3);
 * root = insert(root, 7);
 * int buf[64];
 * size_t n = 0;
 * inOrder(root, buf, 64, &n);
 * for (size_t i = 0; i < n; i++) std::cout << buf[i] << " ";
 * freeTree(root);
 * @endcode
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#ifndef IOUTILS_TREES_TREE_HPP
#define IOUTILS_TREES_TREE_HPP

#include <cstddef>

/**
 * @brief Узел бинарного дерева поиска с целочисленным ключом.
 */
struct BstNode {
  int key; /**< Ключ узла. */
  BstNode *left; /**< Указатель на левое поддерево (или nullptr). */
  BstNode *right; /**< Указатель на правое поддерево (или nullptr). */
  BstNode(int k); /**< Конструктор: создает узел с заданным ключом. */
};

/**
 * @brief Вставка ключа в БДП.
 *
 * Если дерево пустое, создается новый корень. Иначе ключ сравнивается с корнем:
 * меньшие идут в левое поддерево, большие — в правое. При insertDuplicates ==
 * true дубликаты (key == root->key) вставляются в правое поддерево.
 *
 * @param root Текущий корень поддерева (может быть nullptr).
 * @param key Вставляемый ключ.
 * @param insertDuplicates true — дубликаты вставляются в правое поддерево;
 * false — игнорируются.
 * @return Указатель на корень (новый узел при вставке в пустое дерево, иначе
 * root).
 */
BstNode *bstInsert(BstNode *root, int key, bool insertDuplicates = true);

/**
 * @brief Количество узлов в дереве.
 *
 * @param root Корень дерева (может быть nullptr).
 * @return Число узлов (0 для пустого дерева).
 */
int bstSize(const BstNode *root);

/**
 * @brief Обход in-order (левый — корень — правый).
 *
 * Записывает ключи в массив out в порядке возрастания (для БДП).
 *
 * @param root Корень дерева.
 * @param out Массив для записи ключей.
 * @param maxSize Максимальное число записываемых элементов (размер массива
 * out).
 * @param outCount При выходе — фактическое число записанных ключей (обнуляется
 * при входе).
 */
void bstInOrder(const BstNode *root, int *out, size_t maxSize,
                size_t *outCount);

/**
 * @brief Обход pre-order (корень — левый — правый).
 *
 * @param root Корень дерева.
 * @param out Массив для записи ключей.
 * @param maxSize Максимальное число записываемых элементов.
 * @param outCount При выходе — фактическое число записанных ключей.
 */
void bstPreOrder(const BstNode *root, int *out, size_t maxSize,
                 size_t *outCount);

/**
 * @brief Обход post-order (левый — правый — корень).
 *
 * @param root Корень дерева.
 * @param out Массив для записи ключей.
 * @param maxSize Максимальное число записываемых элементов.
 * @param outCount При выходе — фактическое число записанных ключей.
 */
void bstPostOrder(const BstNode *root, int *out, size_t maxSize,
                  size_t *outCount);

/**
 * @brief Поиск ключа в БДП.
 *
 * @param root Корень дерева.
 * @param key Искомый ключ.
 * @return true, если ключ найден, иначе false.
 */
bool bstSearch(const BstNode *root, int key);

/**
 * @brief Высота дерева.
 *
 * Высота пустого дерева равна 0, одного узла — 1.
 *
 * @param root Корень дерева.
 * @return Высота (максимальная длина пути от корня до листа).
 */
int bstHeight(const BstNode *root);

/**
 * @brief Освобождение памяти, занятой деревом.
 *
 * Рекурсивно удаляет все узлы. После вызова указатель root недействителен.
 *
 * @param root Корень дерева (после вызова использовать не следует).
 */
void bstFree(BstNode *root);

/** @brief Алиас типа: Node = BstNode (для кода заданий). */
typedef BstNode Node;

/** @brief Алиас для bstInsert. */
inline Node *insert(Node *root, int key, bool insertDuplicates = true) {
  return bstInsert(root, key, insertDuplicates);
}
/** @brief Алиас для bstInOrder. */
inline void inOrder(const Node *root, int *out, size_t maxSize,
                    size_t *outCount) {
  bstInOrder(root, out, maxSize, outCount);
}
/** @brief Алиас для bstPreOrder. */
inline void preOrder(const Node *root, int *out, size_t maxSize,
                     size_t *outCount) {
  bstPreOrder(root, out, maxSize, outCount);
}
/** @brief Алиас для bstPostOrder. */
inline void postOrder(const Node *root, int *out, size_t maxSize,
                      size_t *outCount) {
  bstPostOrder(root, out, maxSize, outCount);
}
/** @brief Алиас для bstSearch. */
inline bool search(const Node *root, int key) {
  return bstSearch(root, key);
}
/** @brief Алиас для bstHeight. */
inline int height(const Node *root) {
  return bstHeight(root);
}
/** @brief Алиас для bstFree. */
inline void freeTree(Node *root) {
  bstFree(root);
}

#endif
