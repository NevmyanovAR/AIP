/**
 * @file test_tree.cpp
 * @brief Полное тестирование БДП (tree.hpp / tree.cpp): вставка, размер,
 * обходы in/pre/post-order, поиск, высота, освобождение.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include <gtest/gtest.h>
#include <cstddef>
#include "ioutils.hpp"

#define EXPECT_ARRAY_EQ(buf, cnt, ...) \
  do { \
    const int expected[] = {__VA_ARGS__}; \
    const size_t expN = sizeof(expected) / sizeof(expected[0]); \
    EXPECT_EQ((size_t)(cnt), expN); \
    for (size_t i = 0; i < expN && i < (size_t)(cnt); i++) \
      EXPECT_EQ((buf)[i], expected[i]); \
  } while (0)

// ============== Вставка (bstInsert / insert) ==============

TEST(TreeLib, InsertEmpty) {
  BstNode *root = bstInsert(nullptr, 10);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->key, 10);
  EXPECT_EQ(root->left, nullptr);
  EXPECT_EQ(root->right, nullptr);
  bstFree(root);
}

TEST(TreeLib, InsertSingle) {
  Node *root = insert(nullptr, 42);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->key, 42);
  freeTree(root);
}

TEST(TreeLib, InsertOnlyLeft) {
  BstNode *root = nullptr;
  root = bstInsert(root, 10);
  root = bstInsert(root, 5);
  root = bstInsert(root, 1);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->key, 10);
  EXPECT_NE(root->left, nullptr);
  EXPECT_EQ(root->left->key, 5);
  EXPECT_NE(root->left->left, nullptr);
  EXPECT_EQ(root->left->left->key, 1);
  EXPECT_EQ(root->right, nullptr);
  bstFree(root);
}

TEST(TreeLib, InsertOnlyRight) {
  BstNode *root = nullptr;
  root = bstInsert(root, 1);
  root = bstInsert(root, 5);
  root = bstInsert(root, 10);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->key, 1);
  EXPECT_EQ(root->left, nullptr);
  EXPECT_NE(root->right, nullptr);
  EXPECT_EQ(root->right->key, 5);
  EXPECT_NE(root->right->right, nullptr);
  EXPECT_EQ(root->right->right->key, 10);
  bstFree(root);
}

TEST(TreeLib, InsertDuplicatesAllowed) {
  BstNode *root = nullptr;
  root = bstInsert(root, 5, true);
  root = bstInsert(root, 5, true);
  root = bstInsert(root, 5, true);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(root->key, 5);
  EXPECT_EQ(root->left, nullptr);
  ASSERT_NE(root->right, nullptr);
  EXPECT_EQ(root->right->key, 5);
  ASSERT_NE(root->right->right, nullptr);
  EXPECT_EQ(root->right->right->key, 5);
  int buf[8];
  size_t cnt = 0;
  bstInOrder(root, buf, 8, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 5, 5, 5);
  bstFree(root);
}

TEST(TreeLib, InsertDuplicatesIgnored) {
  BstNode *root = nullptr;
  root = bstInsert(root, 5, false);
  root = bstInsert(root, 5, false);
  root = bstInsert(root, 3, false);
  root = bstInsert(root, 3, false);
  ASSERT_NE(root, nullptr);
  EXPECT_EQ(bstSize(root), 2);
  int buf[8];
  size_t cnt = 0;
  bstInOrder(root, buf, 8, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 3, 5);
  bstFree(root);
}

TEST(TreeLib, InsertAlternating) {
  Node *root = nullptr;
  for (int k: {5, 3, 7, 1, 9, 2, 8}) root = insert(root, k);
  int buf[16];
  size_t cnt = 0;
  inOrder(root, buf, 16, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 1, 2, 3, 5, 7, 8, 9);
  freeTree(root);
}

// ============== Размер (bstSize) ==============

TEST(TreeLib, SizeEmpty) {
  EXPECT_EQ(bstSize(nullptr), 0);
}

TEST(TreeLib, SizeOne) {
  BstNode *root = bstInsert(nullptr, 7);
  EXPECT_EQ(bstSize(root), 1);
  bstFree(root);
}

TEST(TreeLib, SizeMultiple) {
  BstNode *root = nullptr;
  root = bstInsert(root, 5);
  root = bstInsert(root, 3);
  root = bstInsert(root, 7);
  root = bstInsert(root, 1);
  root = bstInsert(root, 4);
  root = bstInsert(root, 6);
  root = bstInsert(root, 8);
  EXPECT_EQ(bstSize(root), 7);
  bstFree(root);
}

// ============== Обходы: пустое дерево ==============

TEST(TreeLib, InOrderEmpty) {
  int buf[4];
  size_t cnt = 99;
  bstInOrder(nullptr, buf, 4, &cnt);
  EXPECT_EQ(cnt, 0u);
}

TEST(TreeLib, PreOrderEmpty) {
  int buf[4];
  size_t cnt = 99;
  bstPreOrder(nullptr, buf, 4, &cnt);
  EXPECT_EQ(cnt, 0u);
}

TEST(TreeLib, PostOrderEmpty) {
  int buf[4];
  size_t cnt = 99;
  bstPostOrder(nullptr, buf, 4, &cnt);
  EXPECT_EQ(cnt, 0u);
}

// ============== Обходы: один узел ==============

TEST(TreeLib, TraversalsSingleNode) {
  BstNode *root = bstInsert(nullptr, 42);
  int buf[4];
  size_t cnt = 0;
  bstInOrder(root, buf, 4, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 42);
  cnt = 0;
  bstPreOrder(root, buf, 4, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 42);
  cnt = 0;
  bstPostOrder(root, buf, 4, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 42);
  bstFree(root);
}

// ============== Обходы: полное дерево ==============

TEST(TreeLib, InOrderFullTree) {
  BstNode *root = nullptr;
  for (int k: {5, 3, 7, 1, 4, 6, 8}) root = bstInsert(root, k);
  int buf[16];
  size_t cnt = 0;
  bstInOrder(root, buf, 16, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 1, 3, 4, 5, 6, 7, 8);
  bstFree(root);
}

TEST(TreeLib, PreOrderFullTree) {
  BstNode *root = nullptr;
  for (int k: {5, 3, 7, 1, 4, 6, 8}) root = bstInsert(root, k);
  int buf[16];
  size_t cnt = 0;
  bstPreOrder(root, buf, 16, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 5, 3, 1, 4, 7, 6, 8);
  bstFree(root);
}

TEST(TreeLib, PostOrderFullTree) {
  BstNode *root = nullptr;
  for (int k: {5, 3, 7, 1, 4, 6, 8}) root = bstInsert(root, k);
  int buf[16];
  size_t cnt = 0;
  bstPostOrder(root, buf, 16, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 1, 4, 3, 6, 8, 7, 5);
  bstFree(root);
}

TEST(TreeLib, TraversalsMaxSizeLimit) {
  BstNode *root = nullptr;
  for (int k: {5, 3, 7, 1, 4, 6, 8}) root = bstInsert(root, k);
  int buf[3];
  size_t cnt = 0;
  bstInOrder(root, buf, 3, &cnt);
  EXPECT_EQ(cnt, 3u);
  EXPECT_EQ(buf[0], 1);
  EXPECT_EQ(buf[1], 3);
  EXPECT_EQ(buf[2], 4);
  bstFree(root);
}

// ============== Поиск (bstSearch / search) ==============

TEST(TreeLib, SearchEmpty) {
  EXPECT_FALSE(bstSearch(nullptr, 1));
}

TEST(TreeLib, SearchFoundRoot) {
  BstNode *root = bstInsert(nullptr, 10);
  EXPECT_TRUE(bstSearch(root, 10));
  bstFree(root);
}

TEST(TreeLib, SearchFoundLeft) {
  BstNode *root = nullptr;
  root = bstInsert(root, 10);
  root = bstInsert(root, 5);
  root = bstInsert(root, 3);
  EXPECT_TRUE(bstSearch(root, 3));
  EXPECT_TRUE(bstSearch(root, 5));
  bstFree(root);
}

TEST(TreeLib, SearchFoundRight) {
  BstNode *root = nullptr;
  root = bstInsert(root, 5);
  root = bstInsert(root, 10);
  root = bstInsert(root, 15);
  EXPECT_TRUE(bstSearch(root, 10));
  EXPECT_TRUE(bstSearch(root, 15));
  bstFree(root);
}

TEST(TreeLib, SearchNotFound) {
  BstNode *root = nullptr;
  for (int k: {5, 3, 7, 1, 4, 6, 8}) root = bstInsert(root, k);
  EXPECT_FALSE(bstSearch(root, 0));
  EXPECT_FALSE(bstSearch(root, 2));
  EXPECT_FALSE(bstSearch(root, 9));
  bstFree(root);
}

TEST(TreeLib, SearchAlias) {
  Node *root = nullptr;
  root = insert(root, 5);
  root = insert(root, 3);
  EXPECT_TRUE(search(root, 5));
  EXPECT_TRUE(search(root, 3));
  EXPECT_FALSE(search(root, 4));
  freeTree(root);
}

// ============== Высота (bstHeight / height) ==============

TEST(TreeLib, HeightEmpty) {
  EXPECT_EQ(bstHeight(nullptr), 0);
}

TEST(TreeLib, HeightOneNode) {
  BstNode *root = bstInsert(nullptr, 1);
  EXPECT_EQ(bstHeight(root), 1);
  bstFree(root);
}

TEST(TreeLib, HeightTwoLevels) {
  BstNode *root = nullptr;
  root = bstInsert(root, 5);
  root = bstInsert(root, 3);
  root = bstInsert(root, 7);
  EXPECT_EQ(bstHeight(root), 2);
  bstFree(root);
}

TEST(TreeLib, HeightLeftSkewed) {
  BstNode *root = nullptr;
  for (int k: {5, 4, 3, 2, 1}) root = bstInsert(root, k);
  EXPECT_EQ(bstHeight(root), 5);
  bstFree(root);
}

TEST(TreeLib, HeightRightSkewed) {
  BstNode *root = nullptr;
  for (int k: {1, 2, 3, 4, 5}) root = bstInsert(root, k);
  EXPECT_EQ(bstHeight(root), 5);
  bstFree(root);
}

TEST(TreeLib, HeightBalanced) {
  BstNode *root = nullptr;
  for (int k: {5, 3, 7, 1, 4, 6, 8}) root = bstInsert(root, k);
  EXPECT_EQ(bstHeight(root), 3);
  bstFree(root);
}

TEST(TreeLib, HeightAlias) {
  Node *root = insert(nullptr, 10);
  EXPECT_EQ(height(root), 1);
  freeTree(root);
}

// ============== Освобождение (bstFree / freeTree) ==============

TEST(TreeLib, FreeNull) {
  bstFree(nullptr);
}

TEST(TreeLib, FreeSingle) {
  BstNode *root = bstInsert(nullptr, 1);
  bstFree(root);
}

TEST(TreeLib, FreeTree) {
  Node *root = nullptr;
  for (int k: {5, 3, 7, 1, 4, 6, 8}) root = insert(root, k);
  freeTree(root);
}

// ============== Интеграция: полный сценарий ==============

TEST(TreeLib, FullScenario) {
  BstNode *root = nullptr;
  root = bstInsert(root, 50);
  root = bstInsert(root, 30);
  root = bstInsert(root, 70);
  root = bstInsert(root, 20);
  root = bstInsert(root, 40);
  root = bstInsert(root, 60);
  root = bstInsert(root, 80);
  EXPECT_EQ(bstSize(root), 7);
  EXPECT_EQ(bstHeight(root), 3);
  EXPECT_TRUE(bstSearch(root, 50));
  EXPECT_TRUE(bstSearch(root, 20));
  EXPECT_FALSE(bstSearch(root, 25));
  int buf[16];
  size_t cnt = 0;
  bstInOrder(root, buf, 16, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 20, 30, 40, 50, 60, 70, 80);
  cnt = 0;
  bstPreOrder(root, buf, 16, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 50, 30, 20, 40, 70, 60, 80);
  cnt = 0;
  bstPostOrder(root, buf, 16, &cnt);
  EXPECT_ARRAY_EQ(buf, cnt, 20, 40, 30, 60, 80, 70, 50);
  bstFree(root);
}
