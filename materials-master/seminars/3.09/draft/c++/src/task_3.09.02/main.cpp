/**
 * @file main.cpp
 * @brief Задание 3.09.02 — Рекурсия (уровень 2): степень и числа Фибоначчи.
 *
 * Программа запрашивает основание и показатель степени, выводит a^n;
 * затем запрашивает индекс n и выводит n-е число Фибоначчи (рекурсивно).
 * Использует ioutils для форматированного ввода/вывода.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include <iostream>
#include "ioutils.hpp"

/**
 * @brief Рекурсивно вычисляет целочисленную степень a^n.
 * @param a Основание.
 * @param n Показатель (неотрицательный).
 * @return a в степени n (при n == 0 возвращается 1).
 */
long long power(int a, unsigned n) {

}

/**
 * @brief Рекурсивно вычисляет n-е число Фибоначчи (fib(0)=0, fib(1)=1).
 * @param n Индекс (при n <= 0 возвращается 0).
 * @return fib(n).
 */
long long fib(int n) {

}

/**
 * @brief Точка входа: ввод основания/показателя и индекса Фибоначчи, вывод
 * результатов.
 */
int main() {
  printTitle(3, 9, 2);

  printTitle(3, 9, 2, 1);
  int a = 0;
  int exp = 0;
  IntInputFormat fmt = defaultIntInputFormat();
  fmt.minValue = -10;
  fmt.maxValue = 10;
  inputVar("Enter base (integer, -10..10)", &a, std::cin, std::cout, fmt);
  fmt.minValue = 0;
  fmt.maxValue = 20;
  inputVar("Enter exponent (non-negative, 0..20)", &exp, std::cin, std::cout,
           fmt);
  std::cout << "power(" << a << ", " << exp
            << ") = " << power(static_cast<int>(a), static_cast<unsigned>(exp))
            << std::endl;

  printTitle(3, 9, 2, 2);
  int n = 0;
  fmt.minValue = 0;
  fmt.maxValue = 40;
  inputVar("Enter Fibonacci index n (0..40)", &n, std::cin, std::cout, fmt);
  std::cout << "fib(" << n << ") = " << fib(n) << std::endl;

  return 0;
}
