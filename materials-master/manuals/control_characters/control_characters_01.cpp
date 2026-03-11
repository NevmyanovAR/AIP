#include <iostream>

using namespace std;
 
int main()
{
  cout << "\t\t\tcontrol characters C++"; // Три табуляции и печать сообщения
  cout << "\rreturning carriage: \n"; // Возврат каретки на начало строки и печать сообщения
  cout << "\'formatting\' output with \"escape characters\""; // Одинарные и двойные ковычки
  // Для работы звукового сигнала могут потребоваться дополнительные настройки
  cout << "\a\a\a\a\a\a\a\a\a\a\a\a\a\a" <<endl; // Звуковой сигнал биппера
  return 0;
}