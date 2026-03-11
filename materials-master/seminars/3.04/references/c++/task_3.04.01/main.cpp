#include <cctype> ///< Для функций isdigit()
#include <string> ///< Для работы со строками std::string

#include "../utils.h" ///< Вспомогательные функции: printTitle, inputVar, printAnswer

using namespace std;

/**
 * @brief Основная функция программы.
 *
 * Удаляет все цифровые символы из введенной строки и выводит результат.
 * Использует двухуказательный подход для фильтрации символов без дополнительной
 * памяти.
 *
 * @return 0 при успешном завершении
 */
int main() {
  printTitle(3, 4, 1); // Вывод заголовка задания

  int index, newLength,
      originalLength; ///< Счетчики: текущий индекс, новая длина, исходная длина
  string str = "";    ///< Исходная строка

  // Ввод строки от пользователя
  inputVar("Enter one string", &str, 25);

  // Вывод исходной строки и ее длины
  printAnswer("Original string", str, 25);
  originalLength = str.length();
  printAnswer("Original length", originalLength, 25, 3, false);

  // Проход по строке: копирование только нецифровых символов
  for (index = 0, newLength = 0; index < originalLength; index++) {
    if (!isdigit(str[index])) { // Если символ — не цифра
      str[newLength] = str[index]; // Копируем его в новую позицию
      newLength++; // Увеличиваем индекс записи
    }
  }

  str.resize(newLength); // Устанавливаем новую длину строки

  // Анализ результата
  if (newLength == 0) {
    printAnswer("String is empty!");
  } else if (originalLength == newLength) {
    printAnswer("String was not changed!");
  } else {
    printAnswer("Changed string", str, 25);
    printAnswer("New length", str.length(), 25, 3, false);
  }

  return 0;
}