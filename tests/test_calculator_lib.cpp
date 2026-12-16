// Copyright 2026 Ryabov M

#include <gtest/gtest.h>
#include <string>
#include <cmath>
#include <stdexcept>
#include "../Calculator_lib/TCalculator.h"

// #define CALCULATOR_TESTS
#ifdef CALCULATOR_TESTS
#define TRIG_EPS 1e-10

TEST(CalculatorTest, BasicArithmetic) {
    EXPECT_DOUBLE_EQ(Expression("2+3").calculate(), 5.0);
    EXPECT_DOUBLE_EQ(Expression("10-4").calculate(), 6.0);
    EXPECT_DOUBLE_EQ(Expression("3*5").calculate(), 15.0);
    EXPECT_DOUBLE_EQ(Expression("10/4").calculate(), 2.5);
    EXPECT_DOUBLE_EQ(Expression("2^3").calculate(), 8.0);
}

TEST(CalculatorTest, PrecedenceAndBrackets) {
    EXPECT_DOUBLE_EQ(Expression("2+3*4").calculate(), 14.0);
    EXPECT_DOUBLE_EQ(Expression("(2+3)*4").calculate(), 20.0);
    EXPECT_DOUBLE_EQ(Expression("2^(3+1)").calculate(), 16.0);
    EXPECT_DOUBLE_EQ(Expression("10-2-3").calculate(), 5.0);
}

TEST(CalculatorTest, UnaryMinus) {
    EXPECT_DOUBLE_EQ(Expression("-5").calculate(), -5.0);
    EXPECT_DOUBLE_EQ(Expression("-5+3").calculate(), -2.0);
    EXPECT_DOUBLE_EQ(Expression("3*(-2)").calculate(), -6.0);
    EXPECT_DOUBLE_EQ(Expression("(-5)").calculate(), -5.0);
}

TEST(CalculatorTest, Variables) {
    Expression e("a+b*c");
    e.user_const_input('a', 2.0);
    e.user_const_input('b', 3.0);
    e.user_const_input('c', 4.0);
    EXPECT_DOUBLE_EQ(e.calculate(), 14.0);
}

TEST(CalculatorTest, VariablesInFunctions) {
    Expression e("Sin(x)+y");
    e.user_const_input('x', 0.0);
    e.user_const_input('y', 5.0);
    EXPECT_NEAR(e.calculate(), 5.0, TRIG_EPS);
}

TEST(CalculatorTest, Trigonometry) {
    EXPECT_NEAR(Expression("Sin(0)").calculate(), std::sin(0.0), TRIG_EPS);
    EXPECT_NEAR(Expression("Cos(0)").calculate(), std::cos(0.0), TRIG_EPS);
    EXPECT_NEAR(Expression("Sin(0.785398)").calculate(), std::sin(0.785398),
        TRIG_EPS);
    EXPECT_NEAR(Expression("Cos(0.785398)").calculate(), std::cos(0.785398),
        TRIG_EPS);
    EXPECT_NEAR(Expression("Tan(0)").calculate(), std::tan(0.0), TRIG_EPS);
    EXPECT_NEAR(Expression("Cot(0.785398)").calculate(),
        std::cos(0.785398)/std::sin(0.785398), TRIG_EPS);
}

TEST(CalculatorTest, ComplexExpression) {
    EXPECT_DOUBLE_EQ(Expression("2*Sin(0)+3^2-10/2").calculate(), 4.0);
}

TEST(CalculatorTest, ThrowsOnEmpty) {
    EXPECT_THROW(Expression(""), std::logic_error);
}

TEST(CalculatorTest, ThrowsOnBadStart) {
    EXPECT_THROW(Expression("+5"), std::logic_error);
    EXPECT_THROW(Expression("*5"), std::logic_error);
}

TEST(CalculatorTest, ThrowsOnInvalidPairs) {
    EXPECT_THROW(Expression("5+*3"), std::logic_error);
    EXPECT_THROW(Expression("5 3"), std::logic_error);
}

TEST(CalculatorTest, ThrowsOnUnmatchedBrackets) {
    EXPECT_THROW(Expression("(5+3"), std::logic_error);
    EXPECT_THROW(Expression("5+3)"), std::logic_error);
}

TEST(CalculatorTest, ThrowsOnDivisionByZero) {
    EXPECT_THROW(Expression("5/0").calculate(), std::logic_error);
}

TEST(CalculatorTest, ThrowsOnUnknownChars) {
    EXPECT_THROW(Expression("5&3"), std::logic_error);
    EXPECT_THROW(Expression("5$3"), std::logic_error);
}

TEST(CalculatorTest, ThrowsOnBadVariableInput) {
    Expression e("a+b");
    EXPECT_THROW(e.user_const_input('z', 5.0), std::logic_error);
}
#endif
