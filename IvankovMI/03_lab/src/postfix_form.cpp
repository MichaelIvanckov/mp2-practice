#include "postfix_form.h"

#include "stack.h"

#include <cctype>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

// =========================================================================
//                              Разбор выражения
// =========================================================================
//
// Превращает исходную строку в std::vector<Token> за один проход.
// Заодно проверяет структуру выражения (флаг expectingOperand и баланс
// скобок). Бросает std::invalid_argument при любой лексической или
// структурной ошибке.
//
std::vector<Token> tokenize(const std::string& src) {
    std::vector<Token> tokens;
    const std::size_t n = src.length();
    std::size_t pos = 0;
    bool expectingOperand = true;   // true — ждём начало операнда
    int depth = 0;                  // баланс скобок

    while (pos < n) {
        while (pos < n &&
            std::isspace(static_cast<unsigned char>(src[pos])))
            ++pos;
        if (pos >= n) break;

        const char c = src[pos];

        // Буква — начало имени переменной.
        if (isLetter(c)) {
            if (!expectingOperand)
                throw std::invalid_argument(
                    "expected operator at position " + std::to_string(pos));

            const std::size_t start = pos;
            while (pos < n &&
                (isLetter(src[pos]) || isDigit(src[pos]) || src[pos] == '_'))
                ++pos;

            tokens.push_back(Token::variable(src.substr(start, pos - start)));
            expectingOperand = false;
            continue;
        }

        // Цифра или '.' с последующей цифрой — начало числа.
        if (isDigit(c) ||
            (c == '.' && pos + 1 < n && isDigit(src[pos + 1]))) {
            if (!expectingOperand)
                throw std::invalid_argument(
                    "expected operator at position " + std::to_string(pos));

            const std::size_t start = pos;

            while (pos < n && isDigit(src[pos])) ++pos;

            if (pos < n && src[pos] == '.') {
                ++pos;
                while (pos < n && isDigit(src[pos])) ++pos;
            }

            // Экспонента разбирается, только если после неё есть цифры.
            if (pos < n && (src[pos] == 'e' || src[pos] == 'E')) {
                const std::size_t save = pos;
                ++pos;
                if (pos < n && (src[pos] == '+' || src[pos] == '-'))
                    ++pos;

                if (pos < n && isDigit(src[pos])) {
                    while (pos < n && isDigit(src[pos])) ++pos;
                }
                else {
                    pos = save;   // это не экспонента — откатываемся
                }
            }

            const std::string numStr = src.substr(start, pos - start);
            double value;
            try {
                std::size_t parsed = 0;
                value = std::stod(numStr, &parsed);
                if (parsed != numStr.length())
                    throw std::invalid_argument("trailing chars");
            }
            catch (const std::out_of_range&) {
                throw std::invalid_argument(
                    "number out of range: " + numStr);
            }
            catch (const std::exception&) {
                throw std::invalid_argument("invalid number: " + numStr);
            }

            tokens.push_back(Token::number(value));
            expectingOperand = false;
            continue;
        }

        if (c == '(') {
            if (!expectingOperand)
                throw std::invalid_argument(
                    "expected operator at position " + std::to_string(pos));

            tokens.push_back(Token::lparen());
            ++depth;
            ++pos;
            continue;
        }

        if (c == ')') {
            if (expectingOperand)
                throw std::invalid_argument(
                    "unexpected ')' at position " + std::to_string(pos));
            if (depth == 0)
                throw std::invalid_argument(
                    "unmatched ')' at position " + std::to_string(pos));

            tokens.push_back(Token::rparen());
            --depth;
            ++pos;
            continue;
        }

        // '+', '*', '/' всегда бинарные.
        if (c == '+' || c == '*' || c == '/') {
            if (expectingOperand)
                throw std::invalid_argument(
                    "expected operand at position " + std::to_string(pos));

            tokens.push_back(Token::op(c, false));
            expectingOperand = true;
            ++pos;
            continue;
        }

        // '-' унарный в начале операнда и бинарный после операнда.
        if (c == '-') {
            if (expectingOperand)
                tokens.push_back(Token::op('-', true));
            else {
                tokens.push_back(Token::op('-', false));
                expectingOperand = true;
            }
            ++pos;
            continue;
        }

        throw std::invalid_argument(
            std::string("invalid character '") + c + "' at position "
            + std::to_string(pos));
    }

    if (tokens.empty())
        throw std::invalid_argument("empty expression");
    if (depth != 0)
        throw std::invalid_argument("unmatched '('");
    if (expectingOperand)
        throw std::invalid_argument("unexpected end of expression");

    return tokens;
}

// =========================================================================
//                          Построение постфикса
// =========================================================================
//
// Классический shunting-yard на токенах. Вход структурно валиден
// (гарантирован tokenize), поэтому здесь только правила приоритетов.
// Унарный минус имеет наивысший приоритет и кладётся в стек без выталкивания
// (стандартное правило для префиксных операторов). Бинарные операторы
// выталкивают всё, что имеет приоритет не ниже своего.
//
int precedence(const Token& t) {
    if (t.isUnary()) return 3;              // унарный минус
    const char op = t.asOperator();
    if (op == '*' || op == '/') return 2;
    return 1;                               // +, - бинарные
}

std::vector<Token> buildPostfix(const std::vector<Token>& infix) {
    Stack<Token> opStack(infix.size() + 1);
    std::vector<Token> output;
    output.reserve(infix.size());

    for (const Token& t : infix) {
        if (t.isNumber() || t.isVariable()) {
            output.push_back(t);
        }
        else if (t.isLParen()) {
            opStack.push(t);
        }
        else if (t.isRParen()) {
            while (!opStack.is_empty() && !opStack.top().isLParen()) {
                output.push_back(opStack.top());
                opStack.pop();
            }
            if (opStack.is_empty())
                throw std::logic_error(
                    "mismatched parentheses (postfix builder)");
            opStack.pop();   // выбрасываем '('
        }
        else if (t.isOperator()) {
            if (t.isUnary()) {
                opStack.push(t);
            }
            else {
                while (!opStack.is_empty() &&
                    !opStack.top().isLParen() &&
                    precedence(opStack.top()) >= precedence(t)) {
                    output.push_back(opStack.top());
                    opStack.pop();
                }
                opStack.push(t);
            }
        }
        else {
            throw std::logic_error("unexpected token kind in infix");
        }
    }

    while (!opStack.is_empty()) {
        if (opStack.top().isLParen())
            throw std::logic_error(
                "mismatched parentheses (postfix builder, tail)");
        output.push_back(opStack.top());
        opStack.pop();
    }

    return output;
}

double applyOp(char op, double left, double right) {
    switch (op) {
    case '+': return left + right;
    case '-': return left - right;
    case '*': return left * right;
    case '/':
        if (right == 0.0)
            throw std::runtime_error("division by zero");
        return left / right;
    }
    throw std::logic_error("unknown operator");
}

} // namespace

// =========================================================================
//                             Token: реализация
// =========================================================================

Token::Token(Kind kind)
    : kind_(kind)
{
}

Token::Token()
    : kind_(Kind::Number), num_(0.0)
{
}

Token Token::number(double value) {
    Token t(Kind::Number);
    t.num_ = value;
    return t;
}

Token Token::variable(const std::string& name) {
    Token t(Kind::Variable);
    t.name_ = name;
    return t;
}

Token Token::op(char op, bool unary) {
    Token t(Kind::Operator);
    t.op_ = op;
    t.unary_ = unary;
    return t;
}

Token Token::lparen() {
    return Token(Kind::LParen);
}

Token Token::rparen() {
    return Token(Kind::RParen);
}

double Token::asNumber() const {
    if (!isNumber())
        throw std::logic_error("Token::asNumber on non-number");
    return num_;
}

const std::string& Token::asVariable() const {
    if (!isVariable())
        throw std::logic_error("Token::asVariable on non-variable");
    return name_;
}

char Token::asOperator() const {
    if (!isOperator())
        throw std::logic_error("Token::asOperator on non-operator");
    return op_;
}

std::string Token::toString() const {
    switch (kind_) {
    case Kind::Number: {
        std::ostringstream oss;
        oss << num_;
        return oss.str();
    }
    case Kind::Variable: return name_;
    case Kind::Operator: return unary_ ? std::string("~")
        : std::string(1, op_);
    case Kind::LParen:   return "(";
    case Kind::RParen:   return ")";
    }
    return "";
}

// =========================================================================
//                      ArithmeticExpression: реализация
// =========================================================================

ArithmeticExpression::ArithmeticExpression(const std::string& src) {
    const std::vector<Token> infix = tokenize(src);
    postfix_ = buildPostfix(infix);
}

std::string ArithmeticExpression::GetPostfix() const {
    std::string result;
    for (std::size_t i = 0; i < postfix_.size(); ++i) {
        if (i) result += ' ';
        result += postfix_[i].toString();
    }
    return result;
}

const std::vector<Token>& ArithmeticExpression::GetPostfixTokens() const {
    return postfix_;
}

double ArithmeticExpression::Compute(
    const std::vector<std::pair<std::string, double>>& vars) const
{
    Stack<double> valueStack(postfix_.size() + 1);

    for (const Token& t : postfix_) {
        if (t.isNumber()) {
            valueStack.push(t.asNumber());
        }
        else if (t.isVariable()) {
            bool found = false;
            for (auto it = vars.rbegin(); it != vars.rend(); ++it) {
                if (it->first == t.asVariable()) {
                    valueStack.push(it->second);
                    found = true;
                    break;
                }
            }
            if (!found)
                throw std::runtime_error(
                    "undefined variable: " + t.asVariable());
        }
        else if (t.isUnary()) {
            if (valueStack.is_empty())
                throw std::logic_error(
                    "malformed postfix: unary with no operand");
            const double x = valueStack.top();
            valueStack.pop();
            valueStack.push(-x);
        }
        else if (t.isOperator()) {
            if (valueStack.is_empty())
                throw std::logic_error(
                    "malformed postfix: no right operand");
            const double right = valueStack.top();
            valueStack.pop();

            if (valueStack.is_empty())
                throw std::logic_error(
                    "malformed postfix: no left operand");
            const double left = valueStack.top();
            valueStack.pop();
            valueStack.push(applyOp(t.asOperator(), left, right));
        }
        else {
            throw std::logic_error(
                "unexpected token kind in postfix");
        }
    }

    if (valueStack.is_empty())
        throw std::logic_error("malformed postfix: empty result");
    return valueStack.top();
}
