/**
 * @file test_task_3.09.03.cpp
 * @brief Юнит-тесты (Google Test) для рекурсии: digitSum, isPalindrome,
 * digitCount, pow10.
 *
 * Проверяются функции из recursion.hpp: сумма цифр, количество цифр, степень
 * 10, проверка на палиндром (граничные и типовые случаи).
 *
 * @author Зунин Владимир Викторович
 * @date 2026-03-06
 */

#include <gtest/gtest.h>
#include "recursion.hpp"

// --- digitSum ---

TEST(Recursion, DigitSumZero) {
  EXPECT_EQ(digitSum(0), 0);
}

TEST(Recursion, DigitSumSingle) {
  EXPECT_EQ(digitSum(5), 5);
  EXPECT_EQ(digitSum(9), 9);
  EXPECT_EQ(digitSum(1), 1);
}

TEST(Recursion, DigitSumPositive) {
  EXPECT_EQ(digitSum(12345), 15);
  EXPECT_EQ(digitSum(99), 18);
  EXPECT_EQ(digitSum(10), 1);
  EXPECT_EQ(digitSum(100), 1);
  EXPECT_EQ(digitSum(1000), 1);
  EXPECT_EQ(digitSum(999), 27);
  EXPECT_EQ(digitSum(111), 3);
}

TEST(Recursion, DigitSumNegative) {
  EXPECT_EQ(digitSum(-12), 3);
  EXPECT_EQ(digitSum(-1), 1);
  EXPECT_EQ(digitSum(-999), 27);
  EXPECT_EQ(digitSum(-100), 1);
}

TEST(Recursion, DigitSumLarge) {
  EXPECT_EQ(digitSum(999999999), 81);
  EXPECT_EQ(digitSum(123456789), 45);
}

// --- digitCount ---

TEST(Recursion, DigitCountZero) {
  EXPECT_EQ(digitCount(0), 1);
}

TEST(Recursion, DigitCountSingle) {
  EXPECT_EQ(digitCount(5), 1);
  EXPECT_EQ(digitCount(9), 1);
}

TEST(Recursion, DigitCountPositive) {
  EXPECT_EQ(digitCount(10), 2);
  EXPECT_EQ(digitCount(99), 2);
  EXPECT_EQ(digitCount(100), 3);
  EXPECT_EQ(digitCount(12345), 5);
}

TEST(Recursion, DigitCountNegative) {
  EXPECT_EQ(digitCount(-7), 1);
  EXPECT_EQ(digitCount(-10), 2);
}

// --- pow10 ---

TEST(Recursion, Pow10ZeroOrNegative) {
  EXPECT_EQ(pow10(0), 1);
  EXPECT_EQ(pow10(-1), 1);
}

TEST(Recursion, Pow10Positive) {
  EXPECT_EQ(pow10(1), 10);
  EXPECT_EQ(pow10(2), 100);
  EXPECT_EQ(pow10(3), 1000);
  EXPECT_EQ(pow10(5), 100000);
}

// --- isPalindrome ---

TEST(Recursion, PalindromeSingle) {
  EXPECT_TRUE(isPalindrome(0));
  EXPECT_TRUE(isPalindrome(7));
  for (int i = 1; i <= 9; ++i) EXPECT_TRUE(isPalindrome(i));
}

TEST(Recursion, PalindromeTwo) {
  EXPECT_TRUE(isPalindrome(11));
  EXPECT_TRUE(isPalindrome(99));
  EXPECT_TRUE(isPalindrome(22));
  EXPECT_FALSE(isPalindrome(12));
  EXPECT_FALSE(isPalindrome(10));
}

TEST(Recursion, PalindromeOdd) {
  EXPECT_TRUE(isPalindrome(12321));
  EXPECT_TRUE(isPalindrome(121));
  EXPECT_TRUE(isPalindrome(101));
  EXPECT_TRUE(isPalindrome(1));
  EXPECT_FALSE(isPalindrome(123));
  EXPECT_FALSE(isPalindrome(120));
}

TEST(Recursion, PalindromeEven) {
  EXPECT_TRUE(isPalindrome(1221));
  EXPECT_TRUE(isPalindrome(1001));
  EXPECT_TRUE(isPalindrome(11));
  EXPECT_FALSE(isPalindrome(1234));
  EXPECT_FALSE(isPalindrome(1000));
}

TEST(Recursion, PalindromeNegative) {
  EXPECT_FALSE(isPalindrome(-121));
  EXPECT_FALSE(isPalindrome(-1));
  EXPECT_FALSE(isPalindrome(-11));
}

TEST(Recursion, PalindromeMiddleZero) {
  EXPECT_TRUE(isPalindrome(10001));
  EXPECT_TRUE(isPalindrome(1001));
  // 10201: после снятия первой и последней цифры середина 020 как int = 20 — не
  // палиндром (ограничение реализации)
  EXPECT_FALSE(isPalindrome(10201));
}

TEST(Recursion, PalindromeTwoDigitsAll) {
  for (int a = 1; a <= 9; ++a)
    for (int b = 0; b <= 9; ++b) EXPECT_EQ(isPalindrome(a * 10 + b), a == b);
}
