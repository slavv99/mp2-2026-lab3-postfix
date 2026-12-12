// объявление функций и классов для вычисления арифметических выражений
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

// ошибка в выражении; позиция считается с 1
class TExpressionError : public std::runtime_error
{
private:
  size_t position;
public:
  TExpressionError(const std::string& message, size_t pos) : std::runtime_error(message), position(pos) {}
  size_t GetPosition() const { return position; }
};

// разбор выражения, его перевод в постфиксную форму и вычисление
class TPostfix
{
private:
  enum TType { number, variable, operation, function, bracket };
  struct TToken
{
  TType type;
  std::string text;
  double value;
  size_t position;
};

struct TVariable
{
  std::string name;
  double value;
  bool defined;
};

std::string infix;
std::vector<TToken> postfix;
std::vector<TVariable> variables;

void Parse();
int FindVariable(const std::string& name) const;
static int Priority(const TToken& token);
static bool IsFunction(const std::string& name);

public:
  explicit TPostfix(const std::string& expression);
  std::string GetInfix() const { return infix; }
  std::string GetPostfix() const;

  std::vector<std::string> GetVariableNames() const;
  void SetVariable(const std::string& name, double value);

  double Calculate() const;
};
