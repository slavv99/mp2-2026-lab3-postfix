// тесты для вычисления арифметических выражений
#include "arithmetic.h"
#include <gtest.h>
#include <cmath>
#include <string>

static double Eval(const std::string& s)
{
  return TPostfix(s).Calculate();
}
static size_t ErrorPosition(const std::string& s)
{
  try {TPostfix p(s); p.Calculate();}
  catch (const TExpressionError& e) {return e.GetPosition();}
  return 0;
}

TEST(TPostfix, converts_to_postfix_form)
{
  EXPECT_EQ("a b c * + d -", TPostfix("a+b*c-d").GetPostfix());
  EXPECT_EQ("a b + c *", TPostfix("(a+b)*c").GetPostfix());
}

TEST(TPostfix, respects_priority_and_associativity)
{
  EXPECT_DOUBLE_EQ(7, Eval("1+2*3"));
  EXPECT_DOUBLE_EQ(5, Eval("10-3-2"));
  EXPECT_DOUBLE_EQ(2, Eval("8/2/2"));
  EXPECT_DOUBLE_EQ(9, Eval("(1+2)*3"));
  EXPECT_DOUBLE_EQ(3.75, Eval("1.5*2.5"));
}

TEST(TPostfix, supports_unary_operations)
{
  EXPECT_DOUBLE_EQ(-1, Eval("-3+2"));
  EXPECT_DOUBLE_EQ(-6, Eval("2*-3"));
  EXPECT_DOUBLE_EQ(3, Eval("--3"));
  EXPECT_DOUBLE_EQ(3, Eval("+3"));
}

TEST(TPostfix, calculates_functions)
{
  EXPECT_DOUBLE_EQ(0, Eval("sin(0)"));
  EXPECT_DOUBLE_EQ(1, Eval("cos(0)"));
  EXPECT_DOUBLE_EQ(1, Eval("ln(exp(1))"));
  EXPECT_DOUBLE_EQ(7, Eval("sqrt(4*4)+3"));
  EXPECT_DOUBLE_EQ(-2, Eval("-sqrt(4)"));
}

TEST(TPostfix, handles_any_variables)
{
  TPostfix p("speed*t1 + speed");
  ASSERT_EQ(2u, p.GetVariableNames().size());
  p.SetVariable("speed", 10);
  p.SetVariable("t1", 3);
  EXPECT_DOUBLE_EQ(40, p.Calculate());
  p.SetVariable("t1", 0);
  EXPECT_DOUBLE_EQ(10, p.Calculate());
}

TEST(TPostfix, throws_on_unset_or_unknown_variable)
{
  TPostfix p("x+1");
  EXPECT_THROW(p.Calculate(), TExpressionError);
  EXPECT_ANY_THROW(p.SetVariable("y", 1));
}

TEST(TPostfix, reports_error_position)
{
  EXPECT_EQ(1u, ErrorPosition(""));
  EXPECT_EQ(3u, ErrorPosition("1+*2"));
  EXPECT_EQ(3u, ErrorPosition("2 3"));
  EXPECT_EQ(3u, ErrorPosition("1+"));
  EXPECT_EQ(1u, ErrorPosition("(1+2"));
  EXPECT_EQ(4u, ErrorPosition("1+2)"));
  EXPECT_EQ(2u, ErrorPosition("()"));
  EXPECT_EQ(3u, ErrorPosition("1+$"));
  EXPECT_EQ(4u, ErrorPosition("1.2.3"));
  EXPECT_EQ(5u, ErrorPosition("sin 1"));
  EXPECT_EQ(1u, ErrorPosition("pip(1)"));
}

TEST(TPostfix, reports_math_errors)
{
  EXPECT_EQ(2u, ErrorPosition("1/0"));
  EXPECT_EQ(1u, ErrorPosition("ln(0)"));
  EXPECT_EQ(1u, ErrorPosition("sqrt(-1)"));
}
