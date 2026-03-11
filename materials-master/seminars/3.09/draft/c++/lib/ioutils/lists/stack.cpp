/**
 * @file stack.cpp
 * @brief Реализация стека (LIFO) на одно- или двунаправленном списке
 * (stack.hpp).
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include "lists/stack.hpp"
#include <sstream>

/* IntSingleNode и IntDoubleNode имеют data и next на одинаковых смещениях,
   поэтому для чтения data/next можно приводить к IntSingleNode*. */

#define NODE_DATA(p) (((IntSingleNode *)(p))->data)
#define NODE_NEXT(p) (((IntSingleNode *)(p))->next)

void listInit(Stack &s) {
  s.top = s.bottom = nullptr;
  s.cycled = false;
  s.bidir = false;
}

void listPush(Stack &s, int value) {
  if (!s.bidir) {
    IntSingleNode *node = new IntSingleNode{value, (IntSingleNode *)(s.top)};
    s.top = node;
    if (!s.bottom)
      s.bottom = node;
    if (s.cycled && s.bottom)
      ((IntSingleNode *)(s.bottom))->next = (IntSingleNode *)(s.top);
  } else {
    IntDoubleNode *old_top = (IntDoubleNode *)(s.top);
    IntDoubleNode *node = new IntDoubleNode{value, old_top, nullptr};
    if (old_top)
      old_top->prev = node;
    s.top = node;
    if (!s.bottom)
      s.bottom = node;
    if (s.cycled && s.bottom) {
      ((IntDoubleNode *)(s.bottom))->next = (IntDoubleNode *)(s.top);
      ((IntDoubleNode *)(s.top))->prev = (IntDoubleNode *)(s.bottom);
    }
  }
}

void listPop(Stack &s) {
  if (!s.top)
    return;
  if (!s.bidir) {
    IntSingleNode *temp = (IntSingleNode *)(s.top);
    if (s.cycled && NODE_NEXT(s.top) == s.top) {
      s.top = s.bottom = nullptr;
    } else {
      s.top = NODE_NEXT(s.top);
      if (!s.top)
        s.bottom = nullptr;
      else if (s.cycled && s.bottom)
        ((IntSingleNode *)(s.bottom))->next = (IntSingleNode *)(s.top);
    }
    delete temp;
  } else {
    IntDoubleNode *temp = (IntDoubleNode *)(s.top);
    if (s.cycled && temp->next == temp) {
      s.top = s.bottom = nullptr;
    } else {
      s.top = temp->next;
      if (!s.top)
        s.bottom = nullptr;
      else {
        ((IntDoubleNode *)(s.top))->prev = nullptr;
        if (s.cycled && s.bottom) {
          ((IntDoubleNode *)(s.bottom))->next = (IntDoubleNode *)(s.top);
          ((IntDoubleNode *)(s.top))->prev = (IntDoubleNode *)(s.bottom);
        }
      }
    }
    delete temp;
  }
}

std::optional<int> listPeek(const Stack &s) {
  if (!s.top)
    return std::nullopt;
  return NODE_DATA(s.top);
}

bool listEmpty(const Stack &s) {
  return s.top == nullptr;
}

void listInput(const std::string &title, Stack &s, std::istream &sin,
               std::ostream &sout) {
  if (!title.empty())
    sout << title << ": ";
  int val;
  std::string line;
  while (std::getline(sin, line) && !line.empty()) {
    std::istringstream iss(line);
    if (iss >> val) {
      listPush(s, val);
    }
  }
  if (s.cycled && s.bottom && !s.bidir)
    ((IntSingleNode *)(s.bottom))->next = (IntSingleNode *)(s.top);
  else if (s.cycled && s.bottom && s.bidir) {
    ((IntDoubleNode *)(s.bottom))->next = (IntDoubleNode *)(s.top);
    ((IntDoubleNode *)(s.top))->prev = (IntDoubleNode *)(s.bottom);
  }
}

void listPrint(const std::string &title, const Stack &s, std::ostream &sout) {
  if (listEmpty(s)) {
    sout << title << ": empty\n";
    return;
  }
  sout << title << ": ";
  void *curr = s.top;
  if (s.cycled) {
    do {
      sout << NODE_DATA(curr) << " ";
      curr = NODE_NEXT(curr);
    } while (curr != s.top);
  } else {
    while (curr) {
      sout << NODE_DATA(curr) << " ";
      curr = NODE_NEXT(curr);
    }
  }
  sout << "\n";
}

void listClear(Stack &s) {
  if (s.cycled && s.bottom && !s.bidir)
    ((IntSingleNode *)(s.bottom))->next = nullptr;
  else if (s.cycled && s.bottom && s.bidir)
    ((IntDoubleNode *)(s.bottom))->next = nullptr;
  while (s.top) {
    void *temp = s.top;
    s.top = NODE_NEXT(s.top);
    if (s.bidir)
      delete (IntDoubleNode *)(temp);
    else
      delete (IntSingleNode *)(temp);
  }
  s.bottom = nullptr;
}
