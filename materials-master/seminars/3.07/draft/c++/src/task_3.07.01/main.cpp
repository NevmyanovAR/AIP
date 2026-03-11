/**
 * @file main.cpp
 * @brief Тестирование библиотеки ioutils: стека и очереди (однонаправленные
 * нециклические).
 *
 * Программа выполняет набор тестов для проверки корректности работы
 * однонаправленных нециклических стека (Stack) и очереди (Queue).
 * Проверяются: listInit, listPush, listPop, listPeek, listEmpty,
 * listPrint, listClear, listInput и обработка исключений.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-21
 */

#include <iostream>
#include <fstream>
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
 * Увеличивает счетчики, выводит результат [OK] или [FAIL].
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

// --- Stack tests ---

/**
 * @brief Проверяет инициализацию пустого стека.
 * @return true, если после listInit стек пуст.
 */
bool testStackInitEmpty() {
  Stack s;
  listInit(s);
  return listEmpty(s);
}

/**
 * @brief Проверяет listPush и listPeek стека.
 * @return true, если push и peek возвращают корректное значение.
 */
bool testStackPushPeek() {
  Stack s;
  listInit(s);
  listPush(s, 42);
  bool ok = !listEmpty(s) && listPeek(s) == 42;
  listClear(s);
  return ok;
}

/**
 * @brief Проверяет listPush и listPop стека.
 * @return true, если push и pop работают корректно.
 */
bool testStackPushPop() {
  Stack s;
  listInit(s);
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
 * @brief Проверяет порядок LIFO (последний вошел — первый вышел).
 * @return true, если элементы извлекаются в правильном порядке.
 */
bool testStackLifoOrder() {
  Stack s;
  listInit(s);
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
 * @brief Проверяет вывод стека через listPrint.
 * @return true, если в выводе присутствуют все элементы.
 */
bool testStackPrint() {
  Stack s;
  listInit(s);
  listPush(s, 5);
  listPush(s, 10);
  ostringstream oss;
  listPrint("Stack", s, oss);
  string out = oss.str();
  listClear(s);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/**
 * @brief Проверяет очистку стека через listClear.
 * @return true, если после clear стек пуст.
 */
bool testStackClear() {
  Stack s;
  listInit(s);
  listPush(s, 1);
  listPush(s, 2);
  listClear(s);
  return listEmpty(s);
}

/**
 * @brief Проверяет ввод стека через listInput.
 * @return true, если ввод из потока работает корректно.
 */
bool testStackInput() {
  Stack s;
  listInit(s);
  istringstream iss("1\n2\n3\n\n");
  listInput("", s, iss);
  bool ok = !listEmpty(s) && listPeek(s) == 3;
  listPop(s);
  ok = ok && listPeek(s) == 2;
  listClear(s);
  return ok;
}

/**
 * @brief Проверяет, что listPeek на пустом стеке выбрасывает std::out_of_range.
 * @return true, если исключение перехвачено.
 */
bool testStackPeekEmptyThrows() {
  Stack s;
  listInit(s);
  try {
    listPeek(s);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

// --- Queue tests ---

/**
 * @brief Проверяет инициализацию пустой очереди.
 * @return true, если после listInit очередь пуста.
 */
bool testQueueInitEmpty() {
  Queue q;
  listInit(q);
  q.cycled = false; // однонаправленная нециклическая
  return listEmpty(q);
}

/**
 * @brief Проверяет listPush и listPeek очереди.
 * @return true, если push и peek возвращают корректное значение.
 */
bool testQueuePushPeek() {
  Queue q;
  listInit(q);
  q.cycled = false;
  listPush(q, 42);
  bool ok = !listEmpty(q) && listPeek(q) == 42;
  listClear(q);
  return ok;
}

/**
 * @brief Проверяет listPush и listPop очереди.
 * @return true, если push и pop работают корректно.
 */
bool testQueuePushPop() {
  Queue q;
  listInit(q);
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

/**
 * @brief Проверяет порядок FIFO (первый вошел — первый вышел).
 * @return true, если элементы извлекаются в правильном порядке.
 */
bool testQueueFifoOrder() {
  Queue q;
  listInit(q);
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

/**
 * @brief Проверяет вывод очереди через listPrint.
 * @return true, если в выводе присутствуют все элементы.
 */
bool testQueuePrint() {
  Queue q;
  listInit(q);
  q.cycled = false;
  listPush(q, 5);
  listPush(q, 10);
  ostringstream oss;
  listPrint("Queue", q, oss);
  string out = oss.str();
  listClear(q);
  return out.find("5") != string::npos && out.find("10") != string::npos;
}

/**
 * @brief Проверяет очистку очереди через listClear.
 * @return true, если после clear очередь пуста.
 */
bool testQueueClear() {
  Queue q;
  listInit(q);
  q.cycled = false;
  listPush(q, 1);
  listPush(q, 2);
  listClear(q);
  return listEmpty(q);
}

/**
 * @brief Проверяет ввод очереди через listInput.
 * @return true, если ввод из потока работает корректно.
 */
bool testQueueInput() {
  Queue q;
  listInit(q);
  q.cycled = false;
  istringstream iss("1\n2\n3\n\n");
  listInput("", q, iss);
  bool ok = !listEmpty(q) && listPeek(q) == 1;
  listPop(q);
  ok = ok && listPeek(q) == 2;
  listClear(q);
  return ok;
}

/**
 * @brief Проверяет, что listPeek на пустой очереди выбрасывает
 * std::out_of_range.
 * @return true, если исключение перехвачено.
 */
bool testQueuePeekEmptyThrows() {
  Queue q;
  listInit(q);
  q.cycled = false;
  try {
    listPeek(q);
    return false;
  } catch (const std::out_of_range &) {
    return true;
  }
}

/**
 * @brief Точка входа. Запускает все тесты стека и очереди.
 * @return 0 при успехе, 1 при наличии проваленных тестов.
 */
int main() {
  printTitle(3, 7, 1);

  cout << "\nStack tests:" << endl;
  TEST(testStackInitEmpty);
  TEST(testStackPushPeek);
  TEST(testStackPushPop);
  TEST(testStackLifoOrder);
  TEST(testStackPrint);
  TEST(testStackClear);
  TEST(testStackInput);
  TEST(testStackPeekEmptyThrows);

  cout << "\nQueue tests:" << endl;
  TEST(testQueueInitEmpty);
  TEST(testQueuePushPeek);
  TEST(testQueuePushPop);
  TEST(testQueueFifoOrder);
  TEST(testQueuePrint);
  TEST(testQueueClear);
  TEST(testQueueInput);
  TEST(testQueuePeekEmptyThrows);

  cout << "\n--- " << tests_passed << "/" << tests_run << " tests passed ---"
       << endl;

  return tests_passed == tests_run ? 0 : 1;
}
