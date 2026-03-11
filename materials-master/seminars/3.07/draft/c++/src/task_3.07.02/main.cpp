/**
 * @file main.cpp
 * @brief Тестирование библиотеки ioutils: циклических однонаправленных стека и
 * очереди.
 *
 * Программа выполняет набор тестов для проверки корректности работы
 * циклических однонаправленных стека (Stack) и очереди (Queue).
 * Проверяются: listInit, listPush, listPop, listPeek, listEmpty,
 * listPrint, listClear, listInput и обработка исключений.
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

// --- Stack tests (cycled, циклический однонаправленный стек) ---

/**
 * @brief Проверяет инициализацию пустого циклического стека.
 * @return true, если после listInit стек пуст.
 */
bool testStackCycledInitEmpty() {
  Stack s;
  listInit(s);
  s.cycled = true;
  return listEmpty(s);
}

/**
 * @brief Проверяет listPush и listPeek циклического стека.
 * @return true, если push и peek работают корректно.
 */
bool testStackCycledPushPeek() {
  Stack s;
  listInit(s);
  s.cycled = true;
  listPush(s, 42);
  bool ok = !listEmpty(s) && listPeek(s) == 42;
  listClear(s);
  return ok;
}

/**
 * @brief Проверяет listPush и listPop циклического стека.
 * @return true, если push и pop работают корректно.
 */
bool testStackCycledPushPop() {
  Stack s;
  listInit(s);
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

/**
 * @brief Проверяет порядок LIFO циклического стека.
 * @return true, если элементы извлекаются в правильном порядке.
 */
bool testStackCycledLifoOrder() {
  Stack s;
  listInit(s);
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

/**
 * @brief Проверяет вывод циклического стека через listPrint.
 * @return true, если в выводе присутствуют все элементы.
 */
bool testStackCycledPrint() {
  Stack s;
  listInit(s);
  s.cycled = true;
  listPush(s, 5);
  listPush(s, 10);
  ostringstream oss;
  listPrint("Stack", s, oss);
  string out = oss.str();
  listClear(s);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/**
 * @brief Проверяет очистку циклического стека через listClear.
 * @return true, если после clear стек пуст.
 */
bool testStackCycledClear() {
  Stack s;
  listInit(s);
  s.cycled = true;
  listPush(s, 1);
  listPush(s, 2);
  listClear(s);
  return listEmpty(s);
}

/**
 * @brief Проверяет ввод циклического стека через listInput.
 * @return true, если ввод из потока работает корректно.
 */
bool testStackCycledInput() {
  Stack s;
  listInit(s);
  s.cycled = true;
  istringstream iss("1\n2\n3\n\n");
  listInput("", s, iss);
  bool ok = !listEmpty(s) && listPeek(s) == 3;
  listPop(s);
  ok = ok && listPeek(s) == 2;
  listClear(s);
  return ok;
}

/**
 * @brief Проверяет, что listPeek на пустом циклическом стеке выбрасывает
 * std::out_of_range.
 * @return true, если исключение перехвачено.
 */
bool testStackCycledPeekEmptyThrows() {
  Stack s;
  listInit(s);
  s.cycled = true;
  try {
    listPeek(s);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

// --- Queue tests (cycled, циклическая однонаправленная очередь) ---

/**
 * @brief Проверяет инициализацию пустой циклической очереди.
 * @return true, если после listInit очередь пуста.
 */
bool testQueueCycledInitEmpty() {
  Queue q;
  listInit(q);
  q.cycled = true;
  return listEmpty(q);
}

/**
 * @brief Проверяет listPush и listPeek циклической очереди.
 * @return true, если push и peek работают корректно.
 */
bool testQueueCycledPushPeek() {
  Queue q;
  listInit(q);
  q.cycled = true;
  listPush(q, 42);
  bool ok = !listEmpty(q) && listPeek(q) == 42;
  listClear(q);
  return ok;
}

/**
 * @brief Проверяет listPush и listPop циклической очереди.
 * @return true, если push и pop работают корректно.
 */
bool testQueueCycledPushPop() {
  Queue q;
  listInit(q);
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

/**
 * @brief Проверяет порядок FIFO циклической очереди.
 * @return true, если элементы извлекаются в правильном порядке.
 */
bool testQueueCycledFifoOrder() {
  Queue q;
  listInit(q);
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

/**
 * @brief Проверяет вывод циклической очереди через listPrint.
 * @return true, если в выводе присутствуют все элементы.
 */
bool testQueueCycledPrint() {
  Queue q;
  listInit(q);
  q.cycled = true;
  listPush(q, 5);
  listPush(q, 10);
  ostringstream oss;
  listPrint("Queue", q, oss);
  string out = oss.str();
  listClear(q);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/**
 * @brief Проверяет очистку циклической очереди через listClear.
 * @return true, если после clear очередь пуста.
 */
bool testQueueCycledClear() {
  Queue q;
  listInit(q);
  q.cycled = true;
  listPush(q, 1);
  listPush(q, 2);
  listClear(q);
  return listEmpty(q);
}

/**
 * @brief Проверяет ввод циклической очереди через listInput.
 * @return true, если ввод из потока работает корректно.
 */
bool testQueueCycledInput() {
  Queue q;
  listInit(q);
  q.cycled = true;
  istringstream iss("1\n2\n3\n\n");
  listInput("", q, iss);
  bool ok = !listEmpty(q) && listPeek(q) == 1;
  listPop(q);
  ok = ok && listPeek(q) == 2;
  listClear(q);
  return ok;
}

/**
 * @brief Проверяет, что listPeek на пустой циклической очереди выбрасывает
 * std::out_of_range.
 * @return true, если исключение перехвачено.
 */
bool testQueueCycledPeekEmptyThrows() {
  Queue q;
  listInit(q);
  q.cycled = true;
  try {
    listPeek(q);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

/**
 * @brief Точка входа. Запускает все тесты циклических стека и очереди.
 * @return 0 при успехе, 1 при наличии проваленных тестов.
 */
int main() {
  printTitle(3, 7, 2);

  cout << "\nStack tests (cycled, onedir):" << endl;
  TEST(testStackCycledInitEmpty);
  TEST(testStackCycledPushPeek);
  TEST(testStackCycledPushPop);
  TEST(testStackCycledLifoOrder);
  TEST(testStackCycledPrint);
  TEST(testStackCycledClear);
  TEST(testStackCycledInput);
  TEST(testStackCycledPeekEmptyThrows);

  cout << "\nQueue tests (cycled, onedir):" << endl;
  TEST(testQueueCycledInitEmpty);
  TEST(testQueueCycledPushPeek);
  TEST(testQueueCycledPushPop);
  TEST(testQueueCycledFifoOrder);
  TEST(testQueueCycledPrint);
  TEST(testQueueCycledClear);
  TEST(testQueueCycledInput);
  TEST(testQueueCycledPeekEmptyThrows);

  cout << "\n--- " << tests_passed << "/" << tests_run << " tests passed ---"
       << endl;

  return tests_passed == tests_run ? 0 : 1;
}
