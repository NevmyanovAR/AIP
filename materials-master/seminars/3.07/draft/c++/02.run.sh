#!/bin/bash

echo "Select a program to run:"
echo "1) task_3.07.01"
echo "2) task_3.07.02"
echo "3) task_3.07.03"
echo "4) task_3.07.04"
echo "5) Run all"
read -p "Enter number: " choice

case $choice in
  1)
    ./build/bin/task_3.07.01
    ;;
  2)
    ./build/bin/task_3.07.02
    ;;
  3)
    ./build/bin/task_3.07.03
    ;;
  4)
    ./build/bin/task_3.07.04
    ;;
  5)
    ./build/bin/task_3.07.01
    ./build/bin/task_3.07.02
    ./build/bin/task_3.07.03
    ./build/bin/task_3.07.04
    ;;
  *)
    echo "Invalid choice!"
    exit 1
    ;;
esac