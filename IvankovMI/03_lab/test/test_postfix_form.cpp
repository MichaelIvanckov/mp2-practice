#include <gtest/gtest.h>
#include <string>
#include <vector>
#include <utility>
#include <stdexcept>

#include "postfix_form.h"

// ============================================================
//                       Хелперы
// ============================================================

static std::string pf(const std::string& s) {
    return ArithmeticExpression(s).GetPostfix();
}

static std::vector<Token> pft(const std::string& s) {
    return ArithmeticExpression(s).GetPostfixTokens();
}

// ============================================================
//            1. Конструктор: валидные выражения
// ============================================================

TEST(ConstructorTest, SingleVariable) {
    EXPECT_NO_THROW(ArithmeticExpression("a"));
    EXPECT_NO_THROW(ArithmeticExpression("Z"));
}

TEST(ConstructorTest, SingleNumber) {
    EXPECT_NO_THROW(ArithmeticExpression("2"));
    EXPECT_NO_THROW(ArithmeticExpression("3.14"));
    EXPECT_NO_THROW(ArithmeticExpression(".5"));
    EXPECT_NO_THROW(ArithmeticExpression("5."));
    EXPECT_NO_THROW(ArithmeticExpression("1e10"));
    EXPECT_NO_THROW(ArithmeticExpression("1.5e-3"));
}

TEST(ConstructorTest, MultiCharVariables) {
    EXPECT_NO_THROW(ArithmeticExpression("x1"));
    EXPECT_NO_THROW(ArithmeticExpression("value_of_a"));
    EXPECT_NO_THROW(ArithmeticExpression("a_b1_c"));
    EXPECT_NO_THROW(ArithmeticExpression("x1+y2*z3"));
    EXPECT_NO_THROW(ArithmeticExpression("a1"));    // имя, заканчивающееся цифрой
    EXPECT_NO_THROW(ArithmeticExpression("a1+b2"));
}

TEST(ConstructorTest, SimpleBinaryOps) {
    EXPECT_NO_THROW(ArithmeticExpression("a+b"));
    EXPECT_NO_THROW(ArithmeticExpression("a-b"));
    EXPECT_NO_THROW(ArithmeticExpression("a*b"));
    EXPECT_NO_THROW(ArithmeticExpression("a/b"));
}

TEST(ConstructorTest, PrecedenceAndParens) {
    EXPECT_NO_THROW(ArithmeticExpression("a+b*c"));
    EXPECT_NO_THROW(ArithmeticExpression("(a+b)*c"));
    EXPECT_NO_THROW(ArithmeticExpression("((a))"));
    EXPECT_NO_THROW(ArithmeticExpression("a*(b+c)-d"));
    EXPECT_NO_THROW(ArithmeticExpression("(a+b)*(c-d)"));
    EXPECT_NO_THROW(ArithmeticExpression("((a+b)*c)/(d-e)"));
}

TEST(ConstructorTest, UnaryMinusValid) {
    EXPECT_NO_THROW(ArithmeticExpression("-a"));
    EXPECT_NO_THROW(ArithmeticExpression("-(a+b)"));
    EXPECT_NO_THROW(ArithmeticExpression("a*-b"));
    EXPECT_NO_THROW(ArithmeticExpression("a--b"));   // a - (-b)
    EXPECT_NO_THROW(ArithmeticExpression("a+-b"));   // a + (-b)
    EXPECT_NO_THROW(ArithmeticExpression("--a"));
    EXPECT_NO_THROW(ArithmeticExpression("-a*b"));
    EXPECT_NO_THROW(ArithmeticExpression("a-(-b)"));
    EXPECT_NO_THROW(ArithmeticExpression("-2"));
    EXPECT_NO_THROW(ArithmeticExpression("-2.5"));
}

TEST(ConstructorTest, NumbersInExpression) {
    EXPECT_NO_THROW(ArithmeticExpression("2+3"));
    EXPECT_NO_THROW(ArithmeticExpression("2.5*x"));
    EXPECT_NO_THROW(ArithmeticExpression("2*(x+1)"));
    EXPECT_NO_THROW(ArithmeticExpression("1e10+y"));
    EXPECT_NO_THROW(ArithmeticExpression("1.5e-3*z"));
}

TEST(ConstructorTest, SpacesAllowed) {
    EXPECT_NO_THROW(ArithmeticExpression("  a  +  b  "));
    EXPECT_NO_THROW(ArithmeticExpression("a * ( b + c )"));
    EXPECT_NO_THROW(ArithmeticExpression("a\t+\nb"));
}

// ============================================================
//           2. Конструктор: невалидные выражения
// ============================================================

TEST(ConstructorTest, EmptyOrWhitespaceOnlyThrows) {
    EXPECT_THROW(ArithmeticExpression(""), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("   "), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("\t\n "), std::invalid_argument);
}

TEST(ConstructorTest, LeadingBinaryOpThrows) {
    EXPECT_THROW(ArithmeticExpression("+a"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("*a"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("/a"), std::invalid_argument);
}

TEST(ConstructorTest, TrailingOpThrows) {
    EXPECT_THROW(ArithmeticExpression("a+"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a-"), std::invalid_argument); // бинарный - без операнда
    EXPECT_THROW(ArithmeticExpression("a*"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a/"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a*-"), std::invalid_argument); // унарный в конце
    EXPECT_THROW(ArithmeticExpression("-"), std::invalid_argument);
}

TEST(ConstructorTest, DoubleBinaryOpThrows) {
    EXPECT_THROW(ArithmeticExpression("a++b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a**b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a*/b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a/*b"), std::invalid_argument);
}

TEST(ConstructorTest, TwoOperandsInARowThrows) {
    EXPECT_THROW(ArithmeticExpression("a b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a1 2"), std::invalid_argument); // имя+число
    EXPECT_THROW(ArithmeticExpression("1 a"), std::invalid_argument); // число+имя
    EXPECT_THROW(ArithmeticExpression("12a"), std::invalid_argument); // число+имя без пробела
    EXPECT_THROW(ArithmeticExpression("2.5x"), std::invalid_argument); // число+имя
    EXPECT_THROW(ArithmeticExpression("a 1"), std::invalid_argument); // имя+число
}

TEST(ConstructorTest, UnbalancedParensThrows) {
    EXPECT_THROW(ArithmeticExpression("(a"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a)"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("((a)"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(a))"), std::invalid_argument);
}

TEST(ConstructorTest, EmptyParensThrows) {
    EXPECT_THROW(ArithmeticExpression("()"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(())"), std::invalid_argument);
}

TEST(ConstructorTest, LetterAdjacentToParenThrows) {
    EXPECT_THROW(ArithmeticExpression("a(b)"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(a)b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("(a)(b)"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("2(a)"), std::invalid_argument); // число+скобка
}

TEST(ConstructorTest, InvalidCharactersThrow) {
    EXPECT_THROW(ArithmeticExpression("a%b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a!b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("a@b"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("."), std::invalid_argument); // одинокая точка
    EXPECT_THROW(ArithmeticExpression("a."), std::invalid_argument); // точка в конце
    EXPECT_THROW(ArithmeticExpression("_a"), std::invalid_argument); // имя не может начинаться с _
}

TEST(ConstructorTest, IncompleteExponentThrows) {
    // "1e" => число "1", затем имя "e" => два операнда подряд
    EXPECT_THROW(ArithmeticExpression("1e"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("1e+"), std::invalid_argument);
    EXPECT_THROW(ArithmeticExpression("1e+x"), std::invalid_argument);
}

// ============================================================
//             3. GetPostfix() — строковая форма
// ============================================================
// Формат: токены через пробел, унарный минус — '~'.

TEST(PostfixTest, SingleVariable) {
    EXPECT_EQ(pf("a"), "a");
    EXPECT_EQ(pf("x1"), "x1");
    EXPECT_EQ(pf("value_of_a"), "value_of_a");
}

TEST(PostfixTest, SingleNumber) {
    EXPECT_EQ(pf("2"), "2");
    EXPECT_EQ(pf("3.14"), "3.14");
    // .5 распознаётся как число 0.5, toString печатает "0.5"
    EXPECT_EQ(pf(".5"), "0.5");
    // 5. распознаётся как 5.0, toString печатает "5"
    EXPECT_EQ(pf("5."), "5");
}

TEST(PostfixTest, SimpleAddition) {
    EXPECT_EQ(pf("a+b"), "a b +");
}

TEST(PostfixTest, Precedence) {
    EXPECT_EQ(pf("a+b*c"), "a b c * +");
    EXPECT_EQ(pf("a*b+c"), "a b * c +");
}

TEST(PostfixTest, LeftAssociativity) {
    EXPECT_EQ(pf("a-b-c"), "a b - c -");
    EXPECT_EQ(pf("a/b/c"), "a b / c /");
    EXPECT_EQ(pf("a*b/c"), "a b * c /");
}

TEST(PostfixTest, Parens) {
    EXPECT_EQ(pf("(a+b)*c"), "a b + c *");
    EXPECT_EQ(pf("((a))"), "a");
    EXPECT_EQ(pf("(a+b)"), "a b +");
}

TEST(PostfixTest, Complex) {
    EXPECT_EQ(pf("a*(b+c)-d"), "a b c + * d -");
    EXPECT_EQ(pf("(a+b)*(c-d)"), "a b + c d - *");
    EXPECT_EQ(pf("a+b-c*d/e"), "a b + c d * e / -");
}

TEST(PostfixTest, LongChain) {
    EXPECT_EQ(pf("a+b+c+d+e"), "a b + c + d + e +");
}

TEST(PostfixTest, UnaryMinus) {
    EXPECT_EQ(pf("-a"), "a ~");
    EXPECT_EQ(pf("-(a+b)"), "a b + ~");
    EXPECT_EQ(pf("a*-b"), "a b ~ *");
    EXPECT_EQ(pf("a--b"), "a b ~ -");
    EXPECT_EQ(pf("a-(-b)"), "a b ~ -");
    EXPECT_EQ(pf("--a"), "a ~ ~");
    EXPECT_EQ(pf("-a*b"), "a ~ b *");
    EXPECT_EQ(pf("-2"), "2 ~");
    EXPECT_EQ(pf("-2.5"), "2.5 ~");
}

TEST(PostfixTest, NumbersInExpression) {
    EXPECT_EQ(pf("2+3"), "2 3 +");
    EXPECT_EQ(pf("2.5*x"), "2.5 x *");
    EXPECT_EQ(pf("2*(x+1)"), "2 x 1 + *");
    EXPECT_EQ(pf("2+3*x"), "2 3 x * +");
}

TEST(PostfixTest, MultiCharVariables) {
    EXPECT_EQ(pf("x1+y2*z3"), "x1 y2 z3 * +");
    EXPECT_EQ(pf("value_of_a+value_of_b"),
        "value_of_a value_of_b +");
}

TEST(PostfixTest, SpacesIgnored) {
    EXPECT_EQ(pf("  a  +  b  "), "a b +");
    EXPECT_EQ(pf("a * ( b + c )"), "a b c + *");
    EXPECT_EQ(pf("a\t+\nb"), "a b +");
}

TEST(PostfixTest, Idempotent) {
    ArithmeticExpression e("a+b*c");
    EXPECT_EQ(e.GetPostfix(), "a b c * +");
    EXPECT_EQ(e.GetPostfix(), "a b c * +");
}

// ============================================================
//          4. GetPostfixTokens() — вектор токенов
// ============================================================

TEST(PostfixTokensTest, SimpleAddition) {
    auto tokens = pft("a+b");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_TRUE(tokens[0].isVariable());
    EXPECT_EQ(tokens[0].asVariable(), "a");
    EXPECT_TRUE(tokens[1].isVariable());
    EXPECT_EQ(tokens[1].asVariable(), "b");
    EXPECT_TRUE(tokens[2].isOperator());
    EXPECT_EQ(tokens[2].asOperator(), '+');
    EXPECT_FALSE(tokens[2].isUnary());
}

TEST(PostfixTokensTest, UnaryMinusMarked) {
    auto tokens = pft("-a");
    ASSERT_EQ(tokens.size(), 2u);
    EXPECT_TRUE(tokens[0].isVariable());
    EXPECT_TRUE(tokens[1].isOperator());
    EXPECT_EQ(tokens[1].asOperator(), '-');
    EXPECT_TRUE(tokens[1].isUnary());
}

TEST(PostfixTokensTest, BinaryMinusNotMarked) {
    auto tokens = pft("a-b");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_TRUE(tokens[2].isOperator());
    EXPECT_EQ(tokens[2].asOperator(), '-');
    EXPECT_FALSE(tokens[2].isUnary());
}

TEST(PostfixTokensTest, NumbersPreserved) {
    auto tokens = pft("2+3.5");
    ASSERT_EQ(tokens.size(), 3u);
    EXPECT_TRUE(tokens[0].isNumber());
    EXPECT_DOUBLE_EQ(tokens[0].asNumber(), 2.0);
    EXPECT_TRUE(tokens[1].isNumber());
    EXPECT_DOUBLE_EQ(tokens[1].asNumber(), 3.5);
    EXPECT_TRUE(tokens[2].isOperator());
}

TEST(PostfixTokensTest, NoParensInOutput) {
    auto tokens = pft("(a+b)*c");
    for (const auto& t : tokens) {
        EXPECT_FALSE(t.isLParen());
        EXPECT_FALSE(t.isRParen());
    }
}

TEST(PostfixTokensTest, AgreesWithStringForm) {
    std::vector<std::string> exprs = {
        "a+b", "-a", "a*-b", "2+3*x", "(a+b)*c", "a-b-c"
    };
    for (const auto& e : exprs) {
        ArithmeticExpression ae(e);
        auto tokens = ae.GetPostfixTokens();
        std::string fromTokens;
        for (std::size_t i = 0; i < tokens.size(); ++i) {
            if (i) fromTokens += ' ';
            fromTokens += tokens[i].toString();
        }
        EXPECT_EQ(ae.GetPostfix(), fromTokens) << "expr: " << e;
    }
}

// ============================================================
//                       5. Compute()
// ============================================================

TEST(ComputeTest, SingleVariable) {
    ArithmeticExpression e("a");
    EXPECT_DOUBLE_EQ(e.Compute({ { "a", 5.0 } }), 5.0);
}

TEST(ComputeTest, SingleNumber) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("42").Compute({}), 42.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("3.5").Compute({}), 3.5);
}

TEST(ComputeTest, BasicOps) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("a+b").Compute({ { "a", 3.0 },{ "b", 4.0 } }), 7.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("a-b").Compute({ { "a", 10.0 },{ "b", 4.0 } }), 6.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("a*b").Compute({ { "a", 3.0 },{ "b", 4.0 } }), 12.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("a/b").Compute({ { "a", 12.0 },{ "b", 4.0 } }), 3.0);
}

TEST(ComputeTest, Precedence) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a+b*c").Compute(
            { { "a", 1.0 },{ "b", 2.0 },{ "c", 3.0 } }),
        7.0);
}

TEST(ComputeTest, ParensOverridePrecedence) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("(a+b)*c").Compute(
            { { "a", 1.0 },{ "b", 2.0 },{ "c", 3.0 } }),
        9.0);
}

TEST(ComputeTest, LeftAssociativity) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a-b-c").Compute(
            { { "a", 10.0 },{ "b", 3.0 },{ "c", 2.0 } }),
        5.0);
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a/b/c").Compute(
            { { "a", 100.0 },{ "b", 5.0 },{ "c", 2.0 } }),
        10.0);
}

TEST(ComputeTest, UnaryMinusBasic) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-a").Compute({ { "a", 5.0 } }), -5.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-a").Compute({ { "a", -5.0 } }), 5.0);
}

TEST(ComputeTest, UnaryMinusInExpression) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a*-b").Compute({ { "a", 2.0 },{ "b", 3.0 } }), -6.0);
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a--b").Compute({ { "a", 5.0 },{ "b", 3.0 } }), 8.0);
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("-(a+b)").Compute({ { "a", 1.0 },{ "b", 2.0 } }), -3.0);
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a-(-b)").Compute({ { "a", 5.0 },{ "b", 3.0 } }), 8.0);
}

TEST(ComputeTest, UnaryMinusDouble) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("--a").Compute({ { "a", 5.0 } }), 5.0);
}

TEST(ComputeTest, UnaryMinusOnNumber) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-2").Compute({}), -2.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-2.5").Compute({}), -2.5);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("-2+3").Compute({}), 1.0);
}

TEST(ComputeTest, NumbersInExpression) {
    EXPECT_DOUBLE_EQ(ArithmeticExpression("2+3").Compute({}), 5.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("2*3+4").Compute({}), 10.0);
    EXPECT_DOUBLE_EQ(ArithmeticExpression("2*(3+4)").Compute({}), 14.0);
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("2*x+1").Compute({ { "x", 5.0 } }), 11.0);
}

TEST(ComputeTest, MultiCharVariables) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("x1+y2").Compute({ { "x1", 3.0 },{ "y2", 4.0 } }), 7.0);
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("value_of_a*value_of_b").Compute(
            { { "value_of_a", 2.0 },{ "value_of_b", 3.0 } }),
        6.0);
}

TEST(ComputeTest, SpacesInExpression) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("  a  +  b  ").Compute(
            { { "a", 1.0 },{ "b", 2.0 } }),
        3.0);
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a * ( b + c )").Compute(
            { { "a", 2.0 },{ "b", 3.0 },{ "c", 4.0 } }),
        14.0);
}

TEST(ComputeTest, ComplexExpression) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a*(b+c)-d").Compute(
            { { "a", 2.0 },{ "b", 3.0 },{ "c", 4.0 },{ "d", 5.0 } }),
        9.0);
}

TEST(ComputeTest, AllFourOps) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a+b-c*d/e").Compute(
            { { "a", 10.0 },{ "b", 5.0 },{ "c", 4.0 },
             { "d", 6.0 },{ "e", 2.0 } }),
        3.0);
}

TEST(ComputeTest, NestedParens) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("((a+b)*(c-d))").Compute(
            { { "a", 2.0 },{ "b", 3.0 },{ "c", 10.0 },{ "d", 4.0 } }),
        30.0);
}

TEST(ComputeTest, DeepNesting) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("((((a))))").Compute({ { "a", 42.0 } }), 42.0);
}

TEST(ComputeTest, RepeatedVariable) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a+a*a").Compute({ { "a", 3.0 } }), 12.0);
}

TEST(ComputeTest, NegativeInputs) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a*b+c").Compute(
            { { "a", -2.0 },{ "b", 3.0 },{ "c", 10.0 } }),
        4.0);
}

TEST(ComputeTest, ZeroInputs) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a*b").Compute({ { "a", 0.0 },{ "b", 123.0 } }), 0.0);
}

TEST(ComputeTest, UndefinedVariableThrows) {
    EXPECT_THROW(
        ArithmeticExpression("a+b").Compute({ { "a", 1.0 } }),
        std::runtime_error);
}

TEST(ComputeTest, EmptyVarsOnVariableThrows) {
    EXPECT_THROW(ArithmeticExpression("a").Compute({}), std::runtime_error);
}

TEST(ComputeTest, DuplicateVariableLastWins) {
    ArithmeticExpression e("a+b");
    std::vector<std::pair<std::string, double>> vars = {
        { "a", 1.0 },{ "a", 100.0 },{ "b", 2.0 }
    };
    EXPECT_DOUBLE_EQ(e.Compute(vars), 102.0);
}

TEST(ComputeTest, DuplicateVariableThreeAssignments) {
    ArithmeticExpression e("a");
    std::vector<std::pair<std::string, double>> vars = {
        { "a", 1.0 },{ "a", 2.0 },{ "a", 3.0 }
    };
    EXPECT_DOUBLE_EQ(e.Compute(vars), 3.0);
}

TEST(ComputeTest, DuplicateVariableInComplexExpr) {
    ArithmeticExpression e("a*b+c");
    std::vector<std::pair<std::string, double>> vars = {
        { "a", 2.0 },{ "b", 3.0 },{ "a", 10.0 },{ "c", 1.0 }
    };
    EXPECT_DOUBLE_EQ(e.Compute(vars), 31.0);
}

TEST(ComputeTest, ExtraUnusedVariablesIgnored) {
    ArithmeticExpression e("a+b");
    std::vector<std::pair<std::string, double>> vars = {
        { "a", 1.0 },{ "b", 2.0 },{ "unused", 999.0 },{ "other", -1.0 }
    };
    EXPECT_DOUBLE_EQ(e.Compute(vars), 3.0);
}

TEST(ComputeTest, DivisionByZeroThrows) {
    EXPECT_THROW(
        ArithmeticExpression("a/b").Compute({ { "a", 1.0 },{ "b", 0.0 } }),
        std::runtime_error);
}

TEST(ComputeTest, DivisionByZeroInsideParens) {
    EXPECT_THROW(
        ArithmeticExpression("(a+b)/(c-d)").Compute(
            { { "a", 1.0 },{ "b", 2.0 },{ "c", 5.0 },{ "d", 5.0 } }),
        std::runtime_error);
}

// ============================================================
//                 6. Интеграция / состояние
// ============================================================

TEST(StateTest, GetPostfixThenCompute) {
    ArithmeticExpression e("a+b*c");
    EXPECT_EQ(e.GetPostfix(), "a b c * +");
    EXPECT_DOUBLE_EQ(
        e.Compute({ { "a", 1.0 },{ "b", 2.0 },{ "c", 3.0 } }), 7.0);
    EXPECT_EQ(e.GetPostfix(), "a b c * +");
}

TEST(StateTest, ComputeRepeatedly) {
    ArithmeticExpression e("a+b");
    EXPECT_DOUBLE_EQ(e.Compute({ { "a", 1.0 },{ "b", 2.0 } }), 3.0);
    EXPECT_DOUBLE_EQ(e.Compute({ { "a", 10.0 },{ "b", 20.0 } }), 30.0);
    EXPECT_DOUBLE_EQ(e.Compute({ { "a", -1.0 },{ "b", 1.0 } }), 0.0);
}

TEST(StateTest, CaseSensitiveVariables) {
    EXPECT_DOUBLE_EQ(
        ArithmeticExpression("a+A").Compute({ { "a", 1.0 },{ "A", 2.0 } }), 3.0);
}

TEST(StateTest, UndefinedThenValidStillWorks) {
    ArithmeticExpression e("a+b");
    EXPECT_THROW(e.Compute({ { "a", 1.0 } }), std::runtime_error);
    EXPECT_DOUBLE_EQ(e.Compute({ { "a", 1.0 },{ "b", 2.0 } }), 3.0);
}

TEST(StateTest, GetPostfixTokensIsCopy) {
    ArithmeticExpression e("a+b");
    auto tokens = e.GetPostfixTokens();
    tokens.clear();
    EXPECT_EQ(e.GetPostfix(), "a b +");   // внутреннее состояние не пострадало
}