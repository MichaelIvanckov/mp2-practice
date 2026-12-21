#include <vector>
#include <utility>
#include <stdexcept>
#include <string>

#include "postfix_form.h"

#include <gtest\gtest.h>


// ============================================================
//                     1. КОНСТРУКТОР
// ============================================================

TEST(ConstructorTest, EmptyStringThrows) {
    EXPECT_THROW(ArithmeticExpression(""), std::invalid_argument);
}

TEST(ConstructorTest, SingleLetterIsValid) {
    EXPECT_NO_THROW(ArithmeticExpression("a"));
    EXPECT_NO_THROW(ArithmeticExpression("Z"));
}

TEST(ConstructorTest, TwoLettersInARowThrows) {
    EXPECT_THROW(ArithmeticExpression("ab"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("abc"), std::invalid_argument);
}

TEST(ConstructorTest, LeadingOperatorThrows) {
    EXPECT_THROW(ArithmeticExpression("+a"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("*a"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("-a"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("/a"), std::invalid_argument);
}

TEST(ConstructorTest, TrailingOperatorThrows) {
    EXPECT_THROW(ArithmeticExpression("a+"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a*"), std::invalid_argument);
}

TEST(ConstructorTest, DoubleOperatorsThrow) {
    EXPECT_THROW(ArithmeticExpression("a+-b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a--b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a**b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a*/b"), std::invalid_argument);
}

TEST(ConstructorTest, SpacesAndDigitsRejected) {
    EXPECT_THROW(ArithmeticExpression("a + b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a+1"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("1+a"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a% b"), std::invalid_argument);
}

TEST(ConstructorTest, UnbalancedParensThrow) {
    EXPECT_THROW(ArithmeticExpression("(a"),   std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a)"),   std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("((a)"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(a))"), std::invalid_argument);
}

TEST(ConstructorTest, EmptyParensThrow) {
    EXPECT_THROW(ArithmeticExpression("()"),   std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(())"), std::invalid_argument);
}

TEST(ConstructorTest, LetterAdjacentToParenThrows) {
    // Неявное умножение не поддерживается
    EXPECT_THROW(ArithmeticExpression("a(b)"),   std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(a)b"),   std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(a)(b)"), std::invalid_argument);
}

TEST(ConstructorTest, ParensAsOperandStartAfterOperatorOk) {
    // '(a+b)' — валидно, скобка может начинать операнд после знака
    EXPECT_NO_THROW(ArithmeticExpression("a*(b+c)"));
    EXPECT_NO_THROW(ArithmeticExpression("(a+b)*c"));
    EXPECT_NO_THROW(ArithmeticExpression("a-((b))"));
}

TEST(ConstructorTest, ValidComplexExpressions) {
    EXPECT_NO_THROW(ArithmeticExpression("a+b*c"));
    EXPECT_NO_THROW(ArithmeticExpression("((a))"));
    EXPECT_NO_THROW(ArithmeticExpression("a*(b+c)-d"));
    EXPECT_NO_THROW(ArithmeticExpression("(a+b)*(c-d)"));
    EXPECT_NO_THROW(ArithmeticExpression("((a+b)*c)/(d-e)"));
}

// ============================================================
//                    2. GetPostfix()
// ============================================================

TEST(PostfixTest, SingleVariable) {
    EXPECT_EQ(ArithmeticExpression("a").GetPostfix(), "a");
}

TEST(PostfixTest, SimpleAddition) {
    EXPECT_EQ(ArithmeticExpression("a+b").GetPostfix(), "ab+");
}

TEST(PostfixTest, PrecedenceMulBeforeAdd) {
    EXPECT_EQ(ArithmeticExpression("a+b*c").GetPostfix(), "abc*+");
}

TEST(PostfixTest, PrecedenceAddAfterMul) {
    EXPECT_EQ(ArithmeticExpression("a*b+c").GetPostfix(), "ab*c+");
}

TEST(PostfixTest, LeftAssociativitySub) {
    EXPECT_EQ(ArithmeticExpression("a-b-c").GetPostfix(), "ab-c-");
}

TEST(PostfixTest, LeftAssociativityDiv) {
    EXPECT_EQ(ArithmeticExpression("a/b/c").GetPostfix(), "ab/c/");
}

TEST(PostfixTest, MixedMulDivLeftAssociative) {
    EXPECT_EQ(ArithmeticExpression("a*b/c").GetPostfix(), "ab*c/");
}

TEST(PostfixTest, SimpleParens) {
    EXPECT_EQ(ArithmeticExpression("(a+b)*c").GetPostfix(), "ab+c*");
}

TEST(PostfixTest, NestedParens) {
    EXPECT_EQ(ArithmeticExpression("((a))").GetPostfix(), "a");
}

TEST(PostfixTest, ParensAroundWholeExpression) {
    EXPECT_EQ(ArithmeticExpression("(a+b)").GetPostfix(), "ab+");
}

TEST(PostfixTest, ComplexWithParens) {
    EXPECT_EQ(ArithmeticExpression("a*(b+c)-d").GetPostfix(), "abc+*d-");
    EXPECT_EQ(ArithmeticExpression("(a+b)*(c-d)").GetPostfix(), "ab+cd-*");
}

TEST(PostfixTest, AllFourOperators) {
    // a+b-c*d/e
    // Trace: a b + c d * e / -
    EXPECT_EQ(ArithmeticExpression("a+b-c*d/e").GetPostfix(), "ab+cd*e/-");
}

TEST(PostfixTest, LongChainLeftAssociative) {
    EXPECT_EQ(ArithmeticExpression("a+b+c+d+e").GetPostfix(), "ab+c+d+e+");
}

TEST(PostfixTest, GetPostfixIsIdempotent) {
    // Повторный вызов не должен менять внутреннее состояние
    ArithmeticExpression e("a+b*c");
    const std::string first  = e.GetPostfix();
    const std::string second = e.GetPostfix();
    EXPECT_EQ(first,  "abc*+");
    EXPECT_EQ(second, "abc*+");
}

// ============================================================
//                     3. Compute()
// ============================================================

TEST(ComputeTest, SingleVariable) {
    ArithmeticExpression e("a");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 5.0}}), 5.0);
}

TEST(ComputeTest, Addition) {
    ArithmeticExpression e("a+b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 3.0}, {'b', 4.0}}), 7.0);
}

TEST(ComputeTest, Subtraction) {
    ArithmeticExpression e("a-b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 10.0}, {'b', 4.0}}), 6.0);
}

TEST(ComputeTest, SubtractionNegativeResult) {
    ArithmeticExpression e("a-b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 4.0}, {'b', 10.0}}), -6.0);
}

TEST(ComputeTest, Multiplication) {
    ArithmeticExpression e("a*b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 3.0}, {'b', 4.0}}), 12.0);
}

TEST(ComputeTest, Division) {
    ArithmeticExpression e("a/b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 12.0}, {'b', 4.0}}), 3.0);
}

TEST(ComputeTest, FractionalDivision) {
    ArithmeticExpression e("a/b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 1.0}, {'b', 4.0}}), 0.25);
}

TEST(ComputeTest, Precedence) {
    ArithmeticExpression e("a+b*c");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 1.0}, {'b', 2.0}, {'c', 3.0}}), 7.0);
}

TEST(ComputeTest, ParensOverridePrecedence) {
    ArithmeticExpression e("(a+b)*c");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 1.0}, {'b', 2.0}, {'c', 3.0}}), 9.0);
}

TEST(ComputeTest, LeftAssociativitySub) {
    ArithmeticExpression e("a-b-c");
    // (10-3)-2 = 5, а не 10-(3-2)=9
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 10.0}, {'b', 3.0}, {'c', 2.0}}), 5.0);
}

TEST(ComputeTest, LeftAssociativityDiv) {
    ArithmeticExpression e("a/b/c");
    // (100/5)/2 = 10, а не 100/(5/2)=40
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 100.0}, {'b', 5.0}, {'c', 2.0}}), 10.0);
}

TEST(ComputeTest, ComplexExpression) {
    ArithmeticExpression e("a*(b+c)-d");
    // 2*(3+4)-5 = 9
    EXPECT_DOUBLE_EQ(
        e.Compute({{'a', 2.0}, {'b', 3.0}, {'c', 4.0}, {'d', 5.0}}), 9.0);
}

TEST(ComputeTest, AllFourOperators) {
    ArithmeticExpression e("a+b-c*d/e");
    // 10+5-4*6/2 = 15-12 = 3
    EXPECT_DOUBLE_EQ(
        e.Compute({{'a', 10.0}, {'b', 5.0}, {'c', 4.0},
                   {'d', 6.0},  {'e', 2.0}}),
        3.0);
}

TEST(ComputeTest, NestedParens) {
    ArithmeticExpression e("((a+b)*(c-d))");
    // (2+3)*(10-4) = 30
    EXPECT_DOUBLE_EQ(
        e.Compute({{'a', 2.0}, {'b', 3.0}, {'c', 10.0}, {'d', 4.0}}), 30.0);
}

TEST(ComputeTest, DeepNesting) {
    ArithmeticExpression e("((((a))))");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 42.0}}), 42.0);
}

TEST(ComputeTest, RepeatedVariable) {
    ArithmeticExpression e("a+a*a");
    // 3 + 3*3 = 12
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 3.0}}), 12.0);
}

TEST(ComputeTest, NegativeInputs) {
    ArithmeticExpression e("a*b+c");
    // (-2)*3+10 = 4
    EXPECT_DOUBLE_EQ(
        e.Compute({{'a', -2.0}, {'b', 3.0}, {'c', 10.0}}), 4.0);
}

TEST(ComputeTest, ZeroInputs) {
    ArithmeticExpression e("a*b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 0.0}, {'b', 123.0}}), 0.0);
}

TEST(ComputeTest, UndefinedVariableThrows) {
    ArithmeticExpression e("a+b");
    EXPECT_THROW(e.Compute({{'a', 1.0}}), std::runtime_error);
}

TEST(ComputeTest, EmptyVarListOnSingleVariableThrows) {
    ArithmeticExpression e("a");
    EXPECT_THROW(e.Compute({}), std::runtime_error);
}

TEST(ComputeTest, DuplicateVariableUsesFirst) {
    // Первое вхождение в vector побеждает (поведение, зафиксированное
    // в описании реализации; при необходимости легко поменять на «последнее»)
    ArithmeticExpression e("a+b");
    std::vector<std::pair<char, double>> vars = {
        {'a', 1.0}, {'a', 100.0}, {'b', 2.0}
    };
    EXPECT_DOUBLE_EQ(e.Compute(vars), 3.0);
}

TEST(ComputeTest, ExtraUnusedVariablesIgnored) {
    ArithmeticExpression e("a+b");
    std::vector<std::pair<char, double>> vars = {
        {'a', 1.0}, {'b', 2.0}, {'c', 999.0}, {'z', -1.0}
    };
    EXPECT_DOUBLE_EQ(e.Compute(vars), 3.0);
}

TEST(ComputeTest, DivisionByZeroThrows) {
    ArithmeticExpression e("a/b");
    EXPECT_THROW(e.Compute({{'a', 1.0}, {'b', 0.0}}), std::runtime_error);
}

TEST(ComputeTest, DivisionByZeroInsideParensThrows) {
    ArithmeticExpression e("(a+b)/(c-d)");
    EXPECT_THROW(
        e.Compute({{'a', 1.0}, {'b', 2.0}, {'c', 5.0}, {'d', 5.0}}),
        std::runtime_error);
}

// ============================================================
//         4. Интеграция: состояние не портится, переиспользование
// ============================================================

TEST(StateTest, GetPostfixThenCompute) {
    ArithmeticExpression e("a+b*c");
    EXPECT_EQ(e.GetPostfix(), "abc*+");
    EXPECT_DOUBLE_EQ(
        e.Compute({{'a', 1.0}, {'b', 2.0}, {'c', 3.0}}), 7.0);
    // После Compute объект должен быть пригоден к повторному использованию
    EXPECT_EQ(e.GetPostfix(), "abc*+");
}

TEST(StateTest, ComputeCanBeCalledRepeatedly) {
    ArithmeticExpression e("a+b");
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 1.0},  {'b', 2.0}}),  3.0);
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 10.0}, {'b', 20.0}}), 30.0);
    EXPECT_DOUBLE_EQ(e.Compute({{'a', -1.0}, {'b', 1.0}}),  0.0);
}

TEST(StateTest, CaseSensitiveVariables) {
    ArithmeticExpression e("a+A");
    // 'a' и 'A' — разные переменные
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 1.0}, {'A', 2.0}}), 3.0);
}

TEST(StateTest, UndefinedVariableFollowedByValidComputeStillThrows) {
    ArithmeticExpression e("a+b");
    EXPECT_THROW(e.Compute({{'a', 1.0}}), std::runtime_error);
    // После исключения объект остаётся рабочим
    EXPECT_DOUBLE_EQ(e.Compute({{'a', 1.0}, {'b', 2.0}}), 3.0);
}
