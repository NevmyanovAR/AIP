/**
 * @file main.cpp
 * @brief Задание 3.09.03 — Рекурсия (уровень 3): сумма цифр и проверка
 * палиндрома.
 *
 * Программа запрашивает целое число для суммы цифр (digitSum) и неотрицательное
 * число для проверки на палиндром (isPalindrome), выводит результаты.
 * Логика рекурсии вынесена в recursion.hpp/recursion.cpp; юнит-тесты —
 * task_3.09.03_tests.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include <iostream>
#include "ioutils.hpp"
#include "recursion.hpp"

/**
 * @brief Точка входа: ввод двух чисел, вывод digitSum и isPalindrome.
 */
int main() {
  printTitle(3, 9, 3);

  printTitle(3, 9, 3, 1);
  int num1 = 0;
  IntInputFormat fmt = defaultIntInputFormat();
  inputVar("Enter integer for digit sum", &num1, std::cin, std::cout, fmt);
  std::cout << "digitSum(" << num1 << ") = " << digitSum(num1) << std::endl;

  printTitle(3, 9, 3, 2);
  int num2 = 0;
  inputVar("Enter non-negative integer for palindrome check", &num2, std::cin,
           std::cout, fmt);
  if (num2 < 0)
    std::cout << "isPalindrome(" << num2 << ") = false (negative)" << std::endl;
  else
    std::cout << "isPalindrome(" << num2
              << ") = " << (isPalindrome(num2) ? "true" : "false") << std::endl;

  return 0;
}
