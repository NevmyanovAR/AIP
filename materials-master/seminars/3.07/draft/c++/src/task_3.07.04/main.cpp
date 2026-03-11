/**
 * @file main.cpp
 * @brief Вставка второй очереди после первого четного элемента первой очереди.
 *
 * Программа читает две однонаправленные нециклические очереди из файлов,
 * вставляет вторую очередь после первого четного элемента первой и выводит
 * результат. При отсутствии четных элементов вставка не выполняется.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-02-21
 */

#include <iostream>
#include <fstream>
#include "ioutils.hpp"

using namespace std;

/**
 * @brief Вставляет queue2 в queue1 после первого четного элемента.
 * @param queue1 Очередь, в которую вставляется queue2.
 * @param queue2 Очередь, вставляемая в queue1.
 * @return true, если вставка выполнена; false, если в queue1 нет четных
 * элементов.
 */
bool insert(Queue &queue1, Queue &queue2) {
}

/**
 * @brief Точка входа. Читает очереди из файлов, вызывает insert и выводит
 * результат.
 * @return 0 при успехе; 1 если не удалось открыть файл очереди №1; 2 — файл №2.
 */
int main() {
  printTitle(3, 7, 4);

  Queue queue1, queue2;
  listInit(queue1);
  listInit(queue2);

  std::string fileName1, fileName2;
  ifstream fin1;
  ifstream fin2;

  inputVar("Input filename for file with Queue №1", &fileName1);
  inputVar("Input filename for file with Queue №2", &fileName2);

  fin1.open(fileName1);
  if (!fin1)
    return 1;
  fin2.open(fileName2);
  if (!fin2)
    return 2;

  listInput("", queue1, fin1);
  if (listEmpty(queue1))
    printMessage("Queue #1 is Empty!");
  else {
    listPrint("Queue #1", queue1);
    listInput("", queue2, fin2);
    if (listEmpty(queue2)) {
      printMessage("Queue #2 is Empty!");
      listClear(queue1);
    } else {
      listPrint("Queue #2", queue2);

      if (insert(queue1, queue2))
        listPrint("Changed Queue #1", queue1);
      else
        printMessage("No insertion!");

      listClear(queue1);
    }
  }

  fin1.close();
  fin2.close();

  return 0;
}
