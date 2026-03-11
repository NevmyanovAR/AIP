#include <cctype> ///< Для функций isupper(), isalpha()
#include <string> ///< Для работы со строками std::string

#include "../utils.h" ///< Вспомогательные функции: printTitle, inputVar, printAnswer

using namespace std;

/**
 * @brief Основная функция программы.
 *
 * Сортирует только заглавные буквы английского алфавита в строке по
 * возрастанию. Все остальные символы остаются на своих местах. Используется
 * алгоритм пузырьковой сортировки (или выбора) для пар заглавных букв.
 *
 * @return 0 при успешном завершении
 */
int main() {
  printTitle(3, 4, 2); // Вывод заголовка задания

  int currentIndex; ///< Индекс текущего символа при внешнем цикле
  int comparisonIndex; ///< Индекс символа для сравнения во внутреннем цикле
  int strLength;       ///< Длина строки
  int tempChar; ///< Временная переменная для обмена символов
  bool isSorted; ///< Флаг: были ли произведены перестановки

  string str = ""; // Исходная строка

  // Ввод строки от пользователя
  inputVar("Enter one string", &str, 25);

  // Вывод исходной строки
  printAnswer("Original string", str, 25);
  strLength = str.length();
  isSorted = false; // Изначально считаем, что сортировка не проводилась

  // ...

  // Вывод результата
  if (!isSorted) {
    printAnswer("No sorting!"); // Нечего было сортировать — заглавных букв не
                                // было или они уже упорядочены
  } else {
    printAnswer("Sorted string", str, 25); // Вывод отсортированной строки
  }

  return 0;
}