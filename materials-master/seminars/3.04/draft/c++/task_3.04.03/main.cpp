#include <string> ///< Для работы со строками std::string
#include <cctype> ///< Для функции isdigit()

#include "../utils.h" ///< Вспомогательные функции: printTitle, inputVar, printAnswer

using namespace std;

/**
 * @brief Основная функция программы.
 *
 * Заменяет каждую четную цифру в строке на два нуля ("00").
 * Все остальные символы остаются без изменений.
 * Используется сдвиг символов вправо при расширении строки.
 *
 * @return 0 при успешном завершении
 */
int main() {
  printTitle(3, 4, 3); // Вывод заголовка задания

  int currentIndex; ///< Текущая позиция в строке
  int shiftIndex; ///< Индекс для сдвига символов вправо
  int digitValue; ///< Значение цифрового символа (0-9)
  int newLength; ///< Текущая длина строки после изменений
  bool isChanged; ///< Флаг: были ли произведены изменения

  string str = ""; // Исходная строка

  // Ввод строки от пользователя
  inputVar("Enter one string", &str, 25);

  // Вывод исходной строки и ее длины
  printAnswer("Original string", str, 25);
  printAnswer("Original length", str.length(), 25, 3, false);

  isChanged = false;      // Изначально изменений нет
  currentIndex = 0;       // Начинаем с первого символа
  newLength = str.length(); // Сохраняем текущую длину

  // ...
  
  // Вывод результата
  if (!isChanged) {
    printAnswer("No changes in string!"); // Изменений не было
  } else {
    printAnswer("Changed string", str, 25); // Вывод измененной строки
    printAnswer("New length", str.length(), 25, 3, false); // Вывод новой длины
  }

  return 0;
}