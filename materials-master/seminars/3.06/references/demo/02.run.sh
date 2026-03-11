#!/bin/bash

echo "Выберите программу для запуска:"
echo "1) task_3.06.00_01"
echo "2) task_3.06.00_02"
echo "3) task_3.06.00_03"
echo "4) task_3.06.00_04"
echo "5) Запустить все"
read -p "Введите номер: " choice

case $choice in
    1)
        ./build/bin/task_3.06.00_01
        ;;
    2)
        ./build/bin/task_3.06.00_02
        ;;
    3)
        ./build/bin/task_3.06.00_03
        ;;
    4)
        ./build/bin/task_3.06.00_04
        ;;
    5)
        ./build/bin/task_3.06.00_01
        ./build/bin/task_3.06.00_02
        ./build/bin/task_3.06.00_03
        ./build/bin/task_3.06.00_04
        ;;
    *)
        echo "Неверный выбор!"
        exit 1
        ;;
esac