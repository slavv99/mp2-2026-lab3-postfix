// реализация пользовательского приложения

#include "arithmetic.h"

#include <iostream>
#include <string>

// сообщение об ошибке с указанием позиции
static void ShowError(const std::string& text, const TExpressionError& error)
{
  std::cout << "Ошибка в позиции " << error.GetPosition() << ": " << error.what() << "\n";
  std::cout << "  " << text << "\n";
  std::cout << "  " << std::string(error.GetPosition() - 1, ' ') << "^\n";
}

// ввод значения переменной; можно ввести число или выражение без переменных
static bool ReadValue(const std::string& name, double& value)
{
  std::string line;
  while (true)
  {
    std::cout << name << " = ";
    if (!std::getline(std::cin, line))
      return false;
    try
    {
      value = TPostfix(line).calculate();
      return true;
    }
    catch (const TExpressionError& error)
    {
      ShowError(line, error);
    }
  }
}

int main()
{
  std::cout << "Операции: + - * / ( ), функции: sin cos exp ln sqrt\n";
  std::cout << "Пустая строка - выход\n";

  std::string line;
  while (true)
  {
    std::cout << "\nВыражение: ";
    if (!std::getline(std::cin, line) || line.empty())
      break;

    try
    {
      TPostfix expression(line);
      std::cout << "Постфиксная форма: " << expression.GetPostfix() << "\n";

      std::vector<std::string> names = expression.GetVariableNames();
      for (size_t i = 0; i < names.size(); i++)
      {
        double value = 0;
        if (!ReadValue(names[i], value))
          return 0;
        expression.setvariable(names[i], value);
      }
      std::cout << "Результат: " << expression.calculate() << "\n";
    }
    catch (const TExpressionError& error)
    {
      ShowError(line, error);
    }
  }
  return 0;
}
