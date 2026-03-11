/**
 * @file main.cpp
 * @brief Задание 3.09.01 — Рекурсия (уровень 1): сумма массива и факториал.
 *
 * Программа запрашивает размер и элементы массива, выводит массив и рекурсивную
 * сумму; затем число для факториала и выводит fact(n). Использует ioutils.
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include <iostream>
#include "ioutils.hpp"

/**
 * @brief Рекурсивная сумма элементов массива.
 * @param a Массив целых.
 * @param n Количество элементов.
 * @return Сумма a[0]+...+a[n-1]; 0 при n<=0.
 */
int sumArray(const int a[], int n) {
  if (n <= 0)
    return 0;
  return a[n - 1] + sumArray(a, n - 1);
}

/**
 * @brief Рекурсивный факториал.
 * @param n Аргумент (при n<0 возвращается 0).
 * @return n! при n>=0.
 */
long long fact(int n) {
  if (n < 0)
    return 0;
  if (n <= 1)
    return 1;
  return n * fact(n - 1);
}

/**
 * @brief Точка входа: ввод массива и числа, вывод суммы и факториала.
 */
int main() {
  printTitle(3, 9, 1);

  const int maxSize = 100;
  int n = 0;
  int a[maxSize];
  printTitle(3, 9, 1, 1);
  IntArrayInputFormat arrFmt = defaultIntArrayInputFormat();
  arrFmt.maxSize = maxSize;
  inputVar("Enter array size", &n, a, std::cin, std::cout, arrFmt);

  if (n > 0) {
    printAnswer("Array", n, a);
    std::cout << "Sum (recursive) = " << sumArray(a, n) << std::endl;
  }
  printTitle(3, 9, 1, 2);
  int k = 0;
  IntInputFormat intFmt = defaultIntInputFormat();
  intFmt.minValue = 0;
  intFmt.maxValue = 20;
  inputVar("Enter non-negative integer for factorial (0..20)", &k, std::cin,
           std::cout, intFmt);
  std::cout << "fact(" << k << ") = " << fact(k) << std::endl;

  return 0;
}
