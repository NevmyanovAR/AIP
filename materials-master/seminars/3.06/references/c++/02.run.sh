#!/bin/bash

echo "Выберите программу для запуска:"
echo "1) task_3.06.01"
echo "2) task_3.06.02"
echo "3) Запустить обе"
read -p "Введите номер: " choice

case $choice in
    1)
        ./build/bin/task_3.06.01
        ;;
    2)
        ./build/bin/task_3.06.02
        ;;
    3)
        ./build/bin/task_3.06.01
        ./build/bin/task_3.06.02
        ;;
    *)
        echo "Неверный выбор!"
        exit 1
        ;;
esac