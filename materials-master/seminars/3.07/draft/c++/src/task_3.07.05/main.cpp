#include <iostream>
#include <fstream>
#include "ioutils.hpp"

using namespace std;

bool insert(Queue &queue1, Queue &queue2) {
}

int main() {
  printTitle(3, 7, 1);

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

  bool cycled = false;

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
