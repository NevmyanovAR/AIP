/**
 * @file queue.cpp
 * @brief Реализация очереди (FIFO) на одно- или двунаправленном списке
 * (queue.hpp).
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include "lists/queue.hpp"
#include <sstream>

#define NODE_DATA(p) (((IntSingleNode *)(p))->data)
#define NODE_NEXT(p) (((IntSingleNode *)(p))->next)

void listInit(Queue &q) {
  q.front = q.rear = nullptr;
  q.cycled = false;
  q.bidir = false;
}

void listPush(Queue &q, int value) {
  if (!q.bidir) {
    IntSingleNode *node = new IntSingleNode{value, nullptr};
    if (!q.rear) {
      q.front = q.rear = node;
      if (q.cycled)
        node->next = node;
    } else {
      ((IntSingleNode *)(q.rear))->next = node;
      q.rear = node;
      if (q.cycled)
        node->next = (IntSingleNode *)(q.front);
    }
  } else {
    IntDoubleNode *node =
        new IntDoubleNode{value, nullptr, (IntDoubleNode *)(q.rear)};
    if (!q.rear) {
      q.front = q.rear = node;
      if (q.cycled) {
        node->next = node;
        node->prev = node;
      }
    } else {
      IntDoubleNode *r = (IntDoubleNode *)(q.rear);
      r->next = node;
      q.rear = node;
      if (q.cycled) {
        node->next = (IntDoubleNode *)(q.front);
        ((IntDoubleNode *)(q.front))->prev = node;
      }
    }
  }
}

void listPop(Queue &q) {
  if (!q.front)
    return;
  if (!q.bidir) {
    IntSingleNode *temp = (IntSingleNode *)(q.front);
    q.front = temp->next;
    if (!q.front || (q.cycled && q.front == temp))
      q.front = q.rear = nullptr;
    else if (q.cycled && q.rear)
      ((IntSingleNode *)(q.rear))->next = (IntSingleNode *)(q.front);
    delete temp;
  } else {
    IntDoubleNode *temp = (IntDoubleNode *)(q.front);
    q.front = temp->next;
    if (!q.front || (q.cycled && q.front == temp))
      q.front = q.rear = nullptr;
    else {
      ((IntDoubleNode *)(q.front))->prev = nullptr;
      if (q.cycled && q.rear) {
        ((IntDoubleNode *)(q.rear))->next = (IntDoubleNode *)(q.front);
        ((IntDoubleNode *)(q.front))->prev = (IntDoubleNode *)(q.rear);
      }
    }
    delete temp;
  }
}

std::optional<int> listPeek(const Queue &q) {
  if (!q.front)
    return std::nullopt;
  return NODE_DATA(q.front);
}

bool listEmpty(const Queue &q) {
  return q.front == nullptr;
}

void listInput(const std::string &title, Queue &q, std::istream &sin,
               std::ostream &sout) {
  if (!title.empty())
    sout << title << ": ";
  int val;
  std::string line;
  while (std::getline(sin, line) && !line.empty()) {
    std::istringstream iss(line);
    if (iss >> val) {
      listPush(q, val);
    }
  }
  if (q.cycled && q.rear && !q.bidir)
    ((IntSingleNode *)(q.rear))->next = (IntSingleNode *)(q.front);
  else if (q.cycled && q.rear && q.bidir)
    ((IntDoubleNode *)(q.rear))->next = (IntDoubleNode *)(q.front);
}

void listPrint(const std::string &title, const Queue &q, std::ostream &sout) {
  if (listEmpty(q)) {
    sout << title << ": empty\n";
    return;
  }
  sout << title << ": ";
  void *curr = q.front;
  if (q.cycled) {
    do {
      sout << NODE_DATA(curr) << " ";
      curr = NODE_NEXT(curr);
    } while (curr != q.front);
  } else {
    while (curr) {
      sout << NODE_DATA(curr) << " ";
      curr = NODE_NEXT(curr);
    }
  }
  sout << "\n";
}

void listClear(Queue &q) {
  if (q.cycled && q.rear && !q.bidir)
    ((IntSingleNode *)(q.rear))->next = nullptr;
  else if (q.cycled && q.rear && q.bidir)
    ((IntDoubleNode *)(q.rear))->next = nullptr;
  while (q.front) {
    void *temp = q.front;
    q.front = NODE_NEXT(q.front);
    if (q.bidir)
      delete (IntDoubleNode *)(temp);
    else
      delete (IntSingleNode *)(temp);
  }
  q.rear = nullptr;
}
