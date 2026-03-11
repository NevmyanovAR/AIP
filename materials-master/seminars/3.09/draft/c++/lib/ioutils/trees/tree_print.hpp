/**
 * @file tree_print.hpp
 * @brief Вывод бинарного дерева (БДП с ключом int): вертикальный,
 * горизонтальный, по уровням.
 *
 * Без шаблонов и STL vector; использует деревья из trees/tree.hpp (BstNode).
 * Подключается через ioutils.hpp.
 *
 * @author Семинар 3.09 / ioutils
 * @date 2026
 */

#ifndef IOUTILS_TREES_TREE_PRINT_HPP
#define IOUTILS_TREES_TREE_PRINT_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include "trees/tree.hpp"

namespace tree_print {

/** @name Вертикальное дерево (корень слева, in-order) */

/** @brief Собирает ключи и уровни узлов при in-order обходе в переданные
 * массивы. */
static void verticalInOrderCollect(const BstNode *node, int level, int *levels,
                                   int *keys, size_t maxN, size_t *count) {
  if (!node || *count >= maxN)
    return;
  verticalInOrderCollect(node->left, level + 1, levels, keys, maxN, count);
  if (*count < maxN) {
    levels[*count] = level;
    keys[*count] = node->key;
    (*count)++;
  }
  verticalInOrderCollect(node->right, level + 1, levels, keys, maxN, count);
}

/** @brief Максимальная ширина ключа в символах в поддереве (для выравнивания).
 */
static int maxKeyWidth(const BstNode *node) {
  if (!node)
    return 0;
  int w = 1;
  int k = node->key;
  if (k < 0) {
    w++;
    k = -k;
  }
  while (k >= 10) {
    w++;
    k /= 10;
  }
  int l = maxKeyWidth(node->left);
  int r = maxKeyWidth(node->right);
  if (l > w)
    w = l;
  if (r > w)
    w = r;
  return w;
}

/** @brief Выводит дерево вертикально: корень слева, один узел на строку
 * (in-order). */
inline void printVertical(const BstNode *root, std::ostream &out = std::cout) {
  if (!root)
    return;
  int n = bstSize(root);
  if (n <= 0)
    return;
  int *levels = (int *)std::malloc((size_t)n * sizeof(int));
  int *keys = (int *)std::malloc((size_t)n * sizeof(int));
  if (!levels || !keys) {
    std::free(levels);
    std::free(keys);
    return;
  }
  size_t count = 0;
  verticalInOrderCollect(root, 0, levels, keys, (size_t)n, &count);
  int cellWidth = maxKeyWidth(root);
  if (cellWidth < 1)
    cellWidth = 1;
  int indent = cellWidth + 1;
  for (size_t i = 0; i < count; i++) {
    int lev = levels[i];
    int k = keys[i];
    for (int j = 0; j < lev * indent; j++) out << ' ';
    out << k << '\n';
  }
  std::free(levels);
  std::free(keys);
}

/** @name Горизонтальное дерево (корень по центру, уровни ниже) */

/** @brief Заполняет матрицу ключей по уровням для горизонтального вывода. */
static void horizontalFillLevels(const BstNode *node, int level, int slotIndex,
                                 int slotsOnLevel, int h, int **levelKeys) {
  if (!node)
    return;
  if (level >= h)
    return;
  int *row = levelKeys[level];
  if (slotIndex < (1 << level))
    row[slotIndex] = node->key;
  int nextSlots = slotsOnLevel * 2;
  if (node->left)
    horizontalFillLevels(node->left, level + 1, slotIndex * 2, nextSlots, h,
                         levelKeys);
  if (node->right)
    horizontalFillLevels(node->right, level + 1, slotIndex * 2 + 1, nextSlots,
                         h, levelKeys);
}

/** @brief Выводит дерево горизонтально: корень по центру первой строки, уровни
 * под ним. */
inline void printHorizontal(const BstNode *root,
                            std::ostream &out = std::cout) {
  if (!root)
    return;
  int h = bstHeight(root);
  int cellWidth = maxKeyWidth(root);
  if (cellWidth < 1)
    cellWidth = 1;
  int slotsBottom = 1 << (h - 1);
  int slotWidth = cellWidth + 1;
  int lineWidth = slotsBottom * slotWidth - 1;

  int **levelKeys = (int **)std::malloc((size_t)h * sizeof(int *));
  if (!levelKeys)
    return;
  for (int lev = 0; lev < h; lev++) {
    levelKeys[lev] = (int *)std::malloc((size_t)(1 << lev) * sizeof(int));
    if (!levelKeys[lev]) {
      for (int j = 0; j < lev; j++) std::free(levelKeys[j]);
      std::free(levelKeys);
      return;
    }
    for (int i = 0; i < (1 << lev); i++) levelKeys[lev][i] = -1;
  }
  horizontalFillLevels(root, 0, 0, 1, h, levelKeys);

  char *line = (char *)std::malloc((size_t)(lineWidth + 1));
  if (!line) {
    for (int lev = 0; lev < h; lev++) std::free(levelKeys[lev]);
    std::free(levelKeys);
    return;
  }
  for (int lev = 0; lev < h; lev++) {
    for (int i = 0; i < lineWidth; i++) line[i] = ' ';
    line[lineWidth] = '\0';
    int slotsOnLevel = 1 << lev;
    int slotLen = (lineWidth + 1) / slotsOnLevel;
    for (int i = 0; i < slotsOnLevel; i++) {
      if (levelKeys[lev][i] < 0)
        continue;
      int key = levelKeys[lev][i];
      char buf[32];
      std::snprintf(buf, sizeof(buf), "%d", key);
      int keyLen = 0;
      while (buf[keyLen]) keyLen++;
      int slotStart = i * slotLen;
      int slotCenter = slotStart + slotLen / 2;
      int keyStart = slotCenter - keyLen / 2;
      if (keyStart < slotStart)
        keyStart = slotStart;
      for (int j = 0; j < keyLen && keyStart + j < lineWidth; j++)
        line[keyStart + j] = buf[j];
    }
    out << line << '\n';
  }
  std::free(line);
  for (int lev = 0; lev < h; lev++) std::free(levelKeys[lev]);
  std::free(levelKeys);
}

/** @brief Вывод по уровням (BFS) в одну строку через пробел. */
inline void printLevelOrder(const BstNode *root,
                            std::ostream &out = std::cout) {
  if (!root)
    return;
  int cap = 1;
  int n = bstSize(root);
  if (n > 0)
    cap = n + 1;
  const BstNode **q =
      (const BstNode **)std::malloc((size_t)cap * sizeof(const BstNode *));
  if (!q)
    return;
  int head = 0, tail = 0;
  q[tail++] = root;
  bool first = true;
  while (head < tail) {
    const BstNode *node = q[head++];
    if (!first)
      out << ' ';
    out << node->key;
    first = false;
    if (node->left && tail < cap)
      q[tail++] = node->left;
    if (node->right && tail < cap)
      q[tail++] = node->right;
  }
  out << '\n';
  std::free(q);
}

} // namespace tree_print

#endif // IOUTILS_TREES_TREE_PRINT_HPP
