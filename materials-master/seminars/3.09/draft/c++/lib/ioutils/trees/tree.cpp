/**
 * @file tree.cpp
 * @brief Реализация бинарного дерева поиска (БДП) для trees/tree.hpp.
 *
 * Содержит конструктор BstNode, вставку, обходы в массив, поиск, размер,
 * высоту и освобождение памяти. Вспомогательные функции inOrderImpl,
 * preOrderImpl, postOrderImpl не экспортируются.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include "trees/tree.hpp"

BstNode::BstNode(int k) : key(k), left(nullptr), right(nullptr) {
}

BstNode *bstInsert(BstNode *root, int key, bool insertDuplicates) {

}

int bstSize(const BstNode *root) {

}

static void inOrderImpl(const BstNode *root, int *out, size_t maxSize,
                        size_t *count) {
  
}

void bstInOrder(const BstNode *root, int *out, size_t maxSize,
                size_t *outCount) {
  *outCount = 0;
  inOrderImpl(root, out, maxSize, outCount);
}

static void preOrderImpl(const BstNode *root, int *out, size_t maxSize,
                         size_t *count) {
  
}

void bstPreOrder(const BstNode *root, int *out, size_t maxSize,
                 size_t *outCount) {
  *outCount = 0;
  preOrderImpl(root, out, maxSize, outCount);
}

static void postOrderImpl(const BstNode *root, int *out, size_t maxSize,
                          size_t *count) {
  
}

void bstPostOrder(const BstNode *root, int *out, size_t maxSize,
                  size_t *outCount) {
  *outCount = 0;
  postOrderImpl(root, out, maxSize, outCount);
}

bool bstSearch(const BstNode *root, int key) {
  
}

int bstHeight(const BstNode *root) {
  
}

void bstFree(BstNode *root) {
  
}
