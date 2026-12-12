// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"
#include "stack.h"

#include <cctype>
#include <cmath>
#include <cstdlib>

namespace
{
    bool IsDigit(char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; }
    bool IsLetter(char c) { return std::isalpha(static_cast<unsigned char>(c)) != 0 || c == '_'; }
    bool IsSpace(char c) { return std::isspace(static_cast<unsigned char>(c)) != 0; } 
}

TPostfix::TPostfix(const std::string& expression) : infix(expression)
{
    Parse();
}

bool TPostfix::IsFunction(const std::string& name)
{
    return name == "sin" || name == "cos" || name == "exp" ||
            name == "ln" || name == "sqrt";
}

int TPostfix::Priority(const TToken& token)
{
    if (token.type == BRACKET) return 0;
    if (token.text == "+" || token.text == "-") return 1;
    if (token.text == "*" || token.text == "/") return 2;
    return 3; // унарный минус и функции
}

int TPostfix::FindVariable(const std::string& name) const
{
    for (size_t i = 0; i < variables.size(); i++)
      if (variables[i].name == name)
        return static_cast<int>(i);
    return -1;
}

// проверка выражения и перевод в постфиксную форму
void TPostfix::Parse()
{
    TStack<TToken> operations;
    bool expectOperand = true;
    size_t i = 0;
    const size_t n = infix.size();

    while (i<n)
    {
        char c = infix[i];
        if (IsSpace(c)) {i++; continue;}

        TToken token;
        token.value = 0.0;
        token.position = i + 1;

        if (IsDigit(c) || c == '.')
        {
            if(!expectOperand)
            throw TExpressionError("пропущена операция", i+1);
            size_t start  = i;
            bool hasPoint = false, hasDigit = false;
            while (i<n && (IsDigit(infix[i]) || infix[i] == '.'))
            {
                if (infix[i] == '.')
                {
                if (hasPoint)
                    throw TExpressionError("лишняя точка в числе", i+1);
                hasPoint = true;
                }
                else
                hasDigit = true;
                i++;
            }
            if (!hasDigit)
              throw TExpressionError("некорректное число", start + 1);
            token.type = NUMBER;
            token.text = infix.substr(start, i-start);
            token.value = std::strtod(token.text.c_str(), 0);
            postfix.push_back(token);
            expectOperand = false;
            continue;
        }

        if (IsLetter(c))
        {
            if (!expectOperand)
              throw TExpressionError("пропущена операция", i + 1);
            size_t start = i;
            while (i<n && (IsLetter(infix[i]) || IsDigit(infix[i])))
              i++;
            token.text = infix.substr(start, i-start);

            size_t next = i;
            while (next < n && IsSpace(infix[next]))
              next++;
            bool bracketFollows = next < n && infix[next] == '(';

            if (IsFunction(token.text))
            {
                if (!bracketFollows)
                  throw TExpressionError("после функции ожидается '('", next + 1);
                  token.type = FUNCTION;
                  operations.Push(token);
            }
            else
            {
                if (bracketFollows)
                  throw TExpressionError("неизвестная функция", start + 1);
                token.type = VARIABLE;
                postfix.push_back(token);
                if (FindVariable(token.text) < 0)
                {
                  TVariable variable = { token.text, 0.0, false };
                  variables.push_back(variable);
                }
                expectOperand = false;             
            }
            continue;
        }

        token.text = std::string(1, c);

    if (c == '(')
    {
      if (!expectOperand)
        throw TExpressionError("пропущена операция", i + 1);
      token.type = BRACKET;
      operations.Push(token);
    }
    else if (c == ')')
    {
      if (expectOperand)
        throw TExpressionError("ожидается операнд", i + 1);
      while (!operations.IsEmpty() && operations.Top().type != BRACKET)
        postfix.push_back(operations.Pop());
      if (operations.IsEmpty())
        throw TExpressionError("лишняя закрывающая скобка", i + 1);
      operations.Pop();
      if (!operations.IsEmpty() && operations.Top().type == FUNCTION)
        postfix.push_back(operations.Pop());
    }
    else if (c == '+' || c == '-' || c == '*' || c == '/')
    {
      token.type = OPERATION;
      if (expectOperand)
      {
        if (c == '-')
        {
          token.text = "~";
          operations.Push(token);
        }
        else if (c != '+')  // унарный плюч ничего не меняет
            throw TExpressionError("ожидается операнд", i + 1);
      }
      else
      {
        while (!operations.IsEmpty() && Priority(operations.Top()) >= Priority(token))
          postfix.push_back(operations.Pop());
        operations.Push(token);
        expectOperand = true;
      }
    }
    else
      throw TExpressionError("недопустимый символ", i + 1);

    i++;
  }

  if (expectOperand)
    throw TExpressionError(postfix.empty() && operations.IsEmpty() ? "пустое выражение" : "выражение не закончено", n + 1);

  while (!operations.IsEmpty())
  {
    if (operations.Top().type == BRACKET)
      throw TExpressionError("не закрыта скобка", operations.Top().position);
    postfix.push_back(operations.Pop());
  }
}

std::string TPostfix::GetPostfix() const
{
  std::string result;
  for (size_t i = 0; i < postfix.size(); i++)
  {
    if (i > 0)
        result += ' ';
    result += postfix[i].text;
  }
  return result;
}

std::vector<std::string> TPostfix::GetVariableNames() const
{
  std::vector<std::string> names;
  for (size_t i = 0; i < variables.size(); i++)
    names.push_back(variables[i].name);
  return names;
}

void TPostfix::SetVariable(const std::string& name, double value)
{
  int index = FindVariable(name);
  if (index < 0)
    throw std::invalid_argument("в выражении нет переменной " + name);
  variables[index].value = value;
  variables[index].defined = true;
}

double TPostfix::Calculate() const
{
  TStack<double> values;

  for (size_t i = 0; i < postfix.size(); i++)
  {
    const TToken& token = postfix[i];

    if (token.type == NUMBER)
      values.Push(token.value);
    else if (token.type == VARIABLE)
    {
      const TVariable& variable = variables[FindVariable(token.text)];
      if (!variable.defined)
        throw TExpressionError("не задана переменная " + token.text, token.position);
      values.Push(variable.value);
    }
    else if (token.type == FUNCTION || token.text == "~")
    {
      double x = values.Pop();
      if (token.text == "~") x = -x;
      else if (token.text == "sin") x = std::sin(x);
      else if (token.text == "cos") x = std::cos(x);
      else if (token.text == "exp") x = std::exp(x);
      else if (token.text == "ln")
      {
        if (x <= 0)
          throw TExpressionError("логарифм неположительного числа", token.position);
        x = std::log(x);
      }
      else
      {
        if (x < 0)
          throw TExpressionError("корень из отрицательного числа", token.position);
        x = std::sqrt(x);
      }
      values.Push(x);
    }
    else
    {
      double right = values.Pop();
      double left = values.Pop();
      if (token.text == "+") values.Push(left+right);
      else if (token.text == "-") values.Push(left-right);
      else if (token.text == "*") values.Push(left*right);
      else
      {
        if (right == 0)
          throw TExpressionError("деление на ноль", token.position);
        values.Push(left / right);
      }
    }
  }
  return values.Pop();
}
