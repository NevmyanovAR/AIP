#!/bin/bash

echo "Select a program to run:"
echo "1) task_3.09.01 (recursion: sum, fact)"
echo "2) task_3.09.02 (recursion: power, fib)"
echo "3) task_3.09.03 (recursion: digitSum, palindrome)"
echo "4) Run all programs"
read -p "Enter number: " choice

case $choice in
  1) ./build/bin/task_3.09.01 ;;
  2) ./build/bin/task_3.09.02 ;;
  3) ./build/bin/task_3.09.03 ;;
  4)
    ./build/bin/task_3.09.01
    ./build/bin/task_3.09.02
    ./build/bin/task_3.09.03
    ;;
  *)
    echo "Invalid choice!"
    exit 1
    ;;
esac
