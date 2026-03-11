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

  // Проход по строке
  while (currentIndex < str.length()) {
    if (isdigit(str[currentIndex])) { // Если символ — цифра
      digitValue = str[currentIndex] - '0'; // Преобразуем символ в число
      if (!(digitValue % 2)) { // Проверяем, четная ли цифра
        isChanged = true; // Отмечаем, что строка изменится

        str.resize(newLength + 2); // Увеличиваем строку на 2 символа
        // Сдвигаем все символы вправо на 2 позиции, начиная с текущего
        for (shiftIndex = newLength - 1; shiftIndex >= currentIndex;
             shiftIndex--) {
          str[shiftIndex + 2] = str[shiftIndex];
        }

        str[currentIndex] = '0'; // Заменяем четную цифру на "00"
        str[currentIndex + 1] = '0';

        currentIndex += 3; // Пропускаем добавленные нули
        newLength += 2;    // Обновляем длину строки
      } else {
        currentIndex++; // Если цифра нечетная — переходим к следующему
      }
    } else {
      currentIndex++; // Если не цифра — просто идем дальше
    }
  }

  // Вывод результата
  if (!isChanged) {
    printAnswer("No changes in string!"); // Изменений не было
  } else {
    printAnswer("Changed string", str, 25); // Вывод измененной строки
    printAnswer("New length", str.length(), 25, 3, false); // Вывод новой длины
  }

  return 0;
}