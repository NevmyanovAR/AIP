/**
 * @file main.cpp
 * @brief Тестирование библиотеки ioutils: двунаправленных (циклических и
 * нециклических) стека и очереди.
 *
 * Программа выполняет набор тестов для проверки корректности работы
 * двунаправленных стека (Stack) и очереди (Queue) в вариантах:
 * нециклический и циклический.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-21
 */

#include <iostream>
#include <sstream>
#include <string>
#include "ioutils.hpp"

using namespace std;

static int tests_run = 0; ///< Счетчик запущенных тестов
static int tests_passed = 0; ///< Счетчик пройденных тестов

/**
 * @def TEST(name)
 * @brief Макрос запуска одного теста.
 * @param name Имя функции-теста (без вызова).
 */
#define TEST(name) \
  do { \
    ++tests_run; \
    if (name()) { \
      ++tests_passed; \
      cout << "  [OK] " #name << endl; \
    } else { \
      cerr << "  [FAIL] " #name << endl; \
    } \
  } while (0)

// --- Stack tests (bidir non-cycled, двунаправленный нециклический стек) ---

/** @brief Проверяет инициализацию пустого двунаправленного стека. @return true,
 * если стек пуст. */
bool testStackBidirInitEmpty() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  return listEmpty(s);
}

/** @brief Проверяет listPush и listPeek двунаправленного стека. @return true
 * при корректной работе. */
bool testStackBidirPushPeek() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  listPush(s, 42);
  bool ok = !listEmpty(s) && listPeek(s) == 42;
  listClear(s);
  return ok;
}

/** @brief Проверяет listPush и listPop двунаправленного стека. @return true при
 * корректной работе. */
bool testStackBidirPushPop() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  listPush(s, 10);
  listPush(s, 20);
  listPop(s);
  bool ok = listPeek(s) == 10;
  listPop(s);
  ok = ok && listEmpty(s);
  listClear(s);
  return ok;
}

/** @brief Проверяет порядок LIFO двунаправленного стека. @return true при
 * правильном порядке. */
bool testStackBidirLifoOrder() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  listPush(s, 1);
  listPush(s, 2);
  listPush(s, 3);
  bool ok = listPeek(s) == 3;
  listPop(s);
  ok = ok && listPeek(s) == 2;
  listPop(s);
  ok = ok && listPeek(s) == 1;
  listClear(s);
  return ok;
}

/** @brief Проверяет listPrint двунаправленного стека. @return true, если все
 * элементы в выводе. */
bool testStackBidirPrint() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  listPush(s, 5);
  listPush(s, 10);
  ostringstream oss;
  listPrint("Stack", s, oss);
  string out = oss.str();
  listClear(s);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/** @brief Проверяет listClear двунаправленного стека. @return true, если стек
 * пуст после clear. */
bool testStackBidirClear() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  listPush(s, 1);
  listPush(s, 2);
  listClear(s);
  return listEmpty(s);
}

/** @brief Проверяет listInput двунаправленного стека. @return true при
 * корректном вводе. */
bool testStackBidirInput() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  istringstream iss("1\n2\n3\n\n");
  listInput("", s, iss);
  bool ok = !listEmpty(s) && listPeek(s) == 3;
  listPop(s);
  ok = ok && listPeek(s) == 2;
  listClear(s);
  return ok;
}

/** @brief Проверяет, что listPeek на пустом двунаправленном стеке выбрасывает
 * std::out_of_range. @return true при перехвате. */
bool testStackBidirPeekEmptyThrows() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = false;
  try {
    listPeek(s);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

// --- Stack tests (bidir cycled, двунаправленный циклический стек) ---

/** @brief Проверяет инициализацию пустого двунаправленного циклического стека.
 * @return true, если пуст. */
bool testStackBidirCycledInitEmpty() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  return listEmpty(s);
}

/** @brief Проверяет listPush и listPeek двунаправленного циклического стека. */
bool testStackBidirCycledPushPeek() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  listPush(s, 42);
  bool ok = !listEmpty(s) && listPeek(s) == 42;
  listClear(s);
  return ok;
}

/** @brief Проверяет listPush и listPop двунаправленного циклического стека. */
bool testStackBidirCycledPushPop() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  listPush(s, 10);
  listPush(s, 20);
  listPop(s);
  bool ok = listPeek(s) == 10;
  listPop(s);
  ok = ok && listEmpty(s);
  listClear(s);
  return ok;
}

/** @brief Проверяет порядок LIFO двунаправленного циклического стека. */
bool testStackBidirCycledLifoOrder() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  listPush(s, 1);
  listPush(s, 2);
  listPush(s, 3);
  bool ok = listPeek(s) == 3;
  listPop(s);
  ok = ok && listPeek(s) == 2;
  listPop(s);
  ok = ok && listPeek(s) == 1;
  listClear(s);
  return ok;
}

/** @brief Проверяет listPrint двунаправленного циклического стека. */
bool testStackBidirCycledPrint() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  listPush(s, 5);
  listPush(s, 10);
  ostringstream oss;
  listPrint("Stack", s, oss);
  string out = oss.str();
  listClear(s);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/** @brief Проверяет listClear двунаправленного циклического стека. */
bool testStackBidirCycledClear() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  listPush(s, 1);
  listPush(s, 2);
  listClear(s);
  return listEmpty(s);
}

/** @brief Проверяет listInput двунаправленного циклического стека. */
bool testStackBidirCycledInput() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  istringstream iss("1\n2\n3\n\n");
  listInput("", s, iss);
  bool ok = !listEmpty(s) && listPeek(s) == 3;
  listPop(s);
  ok = ok && listPeek(s) == 2;
  listClear(s);
  return ok;
}

/** @brief Проверяет, что listPeek на пустом двунаправленном циклическом стеке
 * выбрасывает std::out_of_range. */
bool testStackBidirCycledPeekEmptyThrows() {
  Stack s;
  listInit(s);
  s.bidir = true;
  s.cycled = true;
  try {
    listPeek(s);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

// --- Queue tests (bidir non-cycled, двунаправленная нециклическая очередь) ---

/** @brief Проверяет инициализацию пустой двунаправленной очереди. @return true,
 * если очередь пуста. */
bool testQueueBidirInitEmpty() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  return listEmpty(q);
}

/** @brief Проверяет listPush и listPeek двунаправленной очереди. @return true
 * при корректной работе. */
bool testQueueBidirPushPeek() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  listPush(q, 42);
  bool ok = !listEmpty(q) && listPeek(q) == 42;
  listClear(q);
  return ok;
}

/** @brief Проверяет listPush и listPop двунаправленной очереди. @return true
 * при корректной работе. */
bool testQueueBidirPushPop() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  listPush(q, 10);
  listPush(q, 20);
  listPop(q);
  bool ok = listPeek(q) == 20;
  listPop(q);
  ok = ok && listEmpty(q);
  listClear(q);
  return ok;
}

/** @brief Проверяет порядок FIFO двунаправленной очереди. @return true при
 * правильном порядке. */
bool testQueueBidirFifoOrder() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  listPush(q, 1);
  listPush(q, 2);
  listPush(q, 3);
  bool ok = listPeek(q) == 1;
  listPop(q);
  ok = ok && listPeek(q) == 2;
  listPop(q);
  ok = ok && listPeek(q) == 3;
  listPop(q);
  ok = ok && listEmpty(q);
  listClear(q);
  return ok;
}

/** @brief Проверяет listPrint двунаправленной очереди. @return true, если все
 * элементы в выводе. */
bool testQueueBidirPrint() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  listPush(q, 5);
  listPush(q, 10);
  ostringstream oss;
  listPrint("Queue", q, oss);
  string out = oss.str();
  listClear(q);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/** @brief Проверяет listClear двунаправленной очереди. @return true, если
 * очередь пуста после clear. */
bool testQueueBidirClear() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  listPush(q, 1);
  listPush(q, 2);
  listClear(q);
  return listEmpty(q);
}

/** @brief Проверяет listInput двунаправленной очереди. @return true при
 * корректном вводе. */
bool testQueueBidirInput() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  istringstream iss("1\n2\n3\n\n");
  listInput("", q, iss);
  bool ok = !listEmpty(q) && listPeek(q) == 1;
  listPop(q);
  ok = ok && listPeek(q) == 2;
  listClear(q);
  return ok;
}

/** @brief Проверяет, что listPeek на пустой двунаправленной очереди выбрасывает
 * std::out_of_range. @return true при перехвате. */
bool testQueueBidirPeekEmptyThrows() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = false;
  try {
    listPeek(q);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

// --- Queue tests (bidir cycled, двунаправленная циклическая очередь) ---

/** @brief Проверяет инициализацию пустой двунаправленной циклической очереди.
 * @return true, если пуста. */
bool testQueueBidirCycledInitEmpty() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  return listEmpty(q);
}

/** @brief Проверяет listPush и listPeek двунаправленной циклической очереди. */
bool testQueueBidirCycledPushPeek() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  listPush(q, 42);
  bool ok = !listEmpty(q) && listPeek(q) == 42;
  listClear(q);
  return ok;
}

/** @brief Проверяет listPush и listPop двунаправленной циклической очереди. */
bool testQueueBidirCycledPushPop() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  listPush(q, 10);
  listPush(q, 20);
  listPop(q);
  bool ok = listPeek(q) == 20;
  listPop(q);
  ok = ok && listEmpty(q);
  listClear(q);
  return ok;
}

/** @brief Проверяет порядок FIFO двунаправленной циклической очереди. */
bool testQueueBidirCycledFifoOrder() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  listPush(q, 1);
  listPush(q, 2);
  listPush(q, 3);
  bool ok = listPeek(q) == 1;
  listPop(q);
  ok = ok && listPeek(q) == 2;
  listPop(q);
  ok = ok && listPeek(q) == 3;
  listPop(q);
  ok = ok && listEmpty(q);
  listClear(q);
  return ok;
}

/** @brief Проверяет listPrint двунаправленной циклической очереди. */
bool testQueueBidirCycledPrint() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  listPush(q, 5);
  listPush(q, 10);
  ostringstream oss;
  listPrint("Queue", q, oss);
  string out = oss.str();
  listClear(q);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/** @brief Проверяет listClear двунаправленной циклической очереди. */
bool testQueueBidirCycledClear() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  listPush(q, 1);
  listPush(q, 2);
  listClear(q);
  return listEmpty(q);
}

/** @brief Проверяет listInput двунаправленной циклической очереди. */
bool testQueueBidirCycledInput() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  istringstream iss("1\n2\n3\n\n");
  listInput("", q, iss);
  bool ok = !listEmpty(q) && listPeek(q) == 1;
  listPop(q);
  ok = ok && listPeek(q) == 2;
  listClear(q);
  return ok;
}

/** @brief Проверяет, что listPeek на пустой двунаправленной циклической очереди
 * выбрасывает std::out_of_range. */
bool testQueueBidirCycledPeekEmptyThrows() {
  Queue q;
  listInit(q);
  q.bidir = true;
  q.cycled = true;
  try {
    listPeek(q);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

/**
 * @brief Точка входа. Запускает все тесты двунаправленных стека и очереди.
 * @return 0 при успехе, 1 при наличии проваленных тестов.
 */
int main() {
  printTitle(3, 7, 3);

  cout << "\nStack tests (bidir non-cycled):" << endl;
  TEST(testStackBidirInitEmpty);
  TEST(testStackBidirPushPeek);
  TEST(testStackBidirPushPop);
  TEST(testStackBidirLifoOrder);
  TEST(testStackBidirPrint);
  TEST(testStackBidirClear);
  TEST(testStackBidirInput);
  TEST(testStackBidirPeekEmptyThrows);

  cout << "\nStack tests (bidir cycled):" << endl;
  TEST(testStackBidirCycledInitEmpty);
  TEST(testStackBidirCycledPushPeek);
  TEST(testStackBidirCycledPushPop);
  TEST(testStackBidirCycledLifoOrder);
  TEST(testStackBidirCycledPrint);
  TEST(testStackBidirCycledClear);
  TEST(testStackBidirCycledInput);
  TEST(testStackBidirCycledPeekEmptyThrows);

  cout << "\nQueue tests (bidir non-cycled):" << endl;
  TEST(testQueueBidirInitEmpty);
  TEST(testQueueBidirPushPeek);
  TEST(testQueueBidirPushPop);
  TEST(testQueueBidirFifoOrder);
  TEST(testQueueBidirPrint);
  TEST(testQueueBidirClear);
  TEST(testQueueBidirInput);
  TEST(testQueueBidirPeekEmptyThrows);

  cout << "\nQueue tests (bidir cycled):" << endl;
  TEST(testQueueBidirCycledInitEmpty);
  TEST(testQueueBidirCycledPushPeek);
  TEST(testQueueBidirCycledPushPop);
  TEST(testQueueBidirCycledFifoOrder);
  TEST(testQueueBidirCycledPrint);
  TEST(testQueueBidirCycledClear);
  TEST(testQueueBidirCycledInput);
  TEST(testQueueBidirCycledPeekEmptyThrows);

  cout << "\n--- " << tests_passed << "/" << tests_run << " tests passed ---"
       << endl;

  return tests_passed == tests_run ? 0 : 1;
}
