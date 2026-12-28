#ifndef POSTFIX_FORM_H__MIKLE
#define POSTFIX_FORM_H__MIKLE

// Иванков М. И. (c)
// Специально для лабораторной работы на курсе ФИИТ ИИТММ ННГУ

#include <string>
#include <vector>
#include <utility>
#include <stdexcept>
#include <sstream>
#include <cctype>
#include <cstddef>

#include "stack.h"

// =========================================================================
//  Вспомогательные функции (в detail-неймспейсе, чтобы не засорять global)
// =========================================================================
namespace detail {

    inline bool isLetter(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }

    inline bool isDigit(char c) {
        return c >= '0' && c <= '9';
    }

    // ------------------------------------------------------------
    // Строгий разбор вещественного числа: токен должен целиком
    // быть записью одного double (иначе — исключение).
    // ------------------------------------------------------------
    inline double parseNumber(const std::string& s) {
        std::size_t pos = 0;
        double val;
        try {
            val = std::stod(s, &pos);
        }
        catch (const std::exception&) {
            throw std::runtime_error("invalid number: '" + s + "'");
        }
        if (pos != s.size())
            throw std::runtime_error("invalid number: '" + s + "'");
        return val;
    }

} // namespace detail

// =========================================================================
//                                   Token
// =========================================================================
//
// Один атомарный элемент выражения. Может быть:
//   - Number   — вещественное значение (double)
//   - Variable — имя переменной (std::string)
//   - Operator — знак операции (char) + флаг унарности
//   - LParen / RParen — скобки
//
// Унарный минус — это Operator с op=='-' и unary_==true. В строковой
// нотации (toString) он выводится как '~', чтобы не путаться с бинарным.
//
class Token {
public:
    enum class Kind { Number, Variable, Operator, LParen, RParen };

private:
    Kind        kind_;
    double      num_ = 0.0;
    std::string name_;
    char        op_ = 0;
    bool        unary_ = false;

    explicit Token(Kind k) : kind_(k) {}

public:
    // Default ctor требуется Stack<Token> (new T[capacity]).
    // Полученный «пустой» токен не предназначен для использования.
    Token() : kind_(Kind::Number), num_(0.0) {}

    // ---- Фабрики -----------------------------------------------------
    static Token number(double v) {
        Token t(Kind::Number);
        t.num_ = v;
        return t;
    }
    static Token variable(const std::string& name) {
        Token t(Kind::Variable);
        t.name_ = name;
        return t;
    }
    static Token op(char c, bool unary) {
        Token t(Kind::Operator);
        t.op_ = c;
        t.unary_ = unary;
        return t;
    }
    static Token lparen() { return Token(Kind::LParen); }
    static Token rparen() { return Token(Kind::RParen); }

    // ---- Геттеры вида ------------------------------------------------
    Kind kind()      const { return kind_; }
    bool isNumber()  const { return kind_ == Kind::Number; }
    bool isVariable()const { return kind_ == Kind::Variable; }
    bool isOperator()const { return kind_ == Kind::Operator; }
    bool isLParen()  const { return kind_ == Kind::LParen; }
    bool isRParen()  const { return kind_ == Kind::RParen; }
    bool isUnary()   const { return kind_ == Kind::Operator && unary_; }

    // ---- Геттеры нагрузки (с проверкой вида) -------------------------
    double asNumber() const {
        if (!isNumber())
            throw std::logic_error("Token::asNumber on non-number");
        return num_;
    }
    const std::string& asVariable() const {
        if (!isVariable())
            throw std::logic_error("Token::asVariable on non-variable");
        return name_;
    }
    char asOperator() const {
        if (!isOperator())
            throw std::logic_error("Token::asOperator on non-operator");
        return op_;
    }

    // ---- Человекочитаемое представление ------------------------------
    // Унарный минус => '~', чтобы отличать от бинарного '-' в постфиксе.
    std::string toString() const {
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
};

// =========================================================================
//                                 Tokenizer
// =========================================================================
//
// Превращает исходную строку в std::vector<Token> за один проход.
// Заодно валидирует структуру выражения (флаг expectingOperand,
// баланс скобок). Бросает std::invalid_argument при любой лексической
// или структурной ошибке.
//
class Tokenizer {
public:
    static std::vector<Token> tokenize(const std::string& src) {
        std::vector<Token> tokens;
        const std::size_t n = src.length();
        std::size_t pos = 0;
        bool expectingOperand = true;   // true — ждём начало операнда
        int  depth = 0;                 // баланс скобок

        while (pos < n) {
            // --- пропускаем whitespace ---
            while (pos < n &&
                std::isspace(static_cast<unsigned char>(src[pos])))
                ++pos;
            if (pos >= n) break;

            const char c = src[pos];

            // --- буква => имя переменной -----------------------------
            if (detail::isLetter(c)) {
                if (!expectingOperand)
                    throw std::invalid_argument(
                        "expected operator at position " + std::to_string(pos));
                const std::size_t start = pos;
                while (pos < n &&
                    (detail::isLetter(src[pos]) ||
                        detail::isDigit(src[pos]) ||
                        src[pos] == '_'))
                    ++pos;
                tokens.push_back(Token::variable(src.substr(start, pos - start)));
                expectingOperand = false;
                continue;
            }

            // --- цифра или '.'+цифра => число ------------------------
            if (detail::isDigit(c) ||
                (c == '.' && pos + 1 < n && detail::isDigit(src[pos + 1]))) {
                if (!expectingOperand)
                    throw std::invalid_argument(
                        "expected operator at position " + std::to_string(pos));
                const std::size_t start = pos;

                // целая часть
                while (pos < n && detail::isDigit(src[pos])) ++pos;
                // дробная часть
                if (pos < n && src[pos] == '.') {
                    ++pos;
                    while (pos < n && detail::isDigit(src[pos])) ++pos;
                }
                // экспонента (только если после неё есть цифры)
                if (pos < n && (src[pos] == 'e' || src[pos] == 'E')) {
                    const std::size_t save = pos;
                    ++pos;
                    if (pos < n && (src[pos] == '+' || src[pos] == '-'))
                        ++pos;
                    if (pos < n && detail::isDigit(src[pos])) {
                        while (pos < n && detail::isDigit(src[pos])) ++pos;
                    }
                    else {
                        pos = save;  // не экспонента — откат
                    }
                }

                const std::string numStr = src.substr(start, pos - start);
                double val;
                try {
                    std::size_t parsed = 0;
                    val = std::stod(numStr, &parsed);
                    if (parsed != numStr.length())
                        throw std::invalid_argument("trailing chars");
                }
                catch (const std::out_of_range&) {
                    throw std::invalid_argument(
                        "number out of range: " + numStr);
                }
                catch (const std::exception&) {
                    throw std::invalid_argument(
                        "invalid number: " + numStr);
                }
                tokens.push_back(Token::number(val));
                expectingOperand = false;
                continue;
            }

            // --- '(' -------------------------------------------------
            if (c == '(') {
                if (!expectingOperand)
                    throw std::invalid_argument(
                        "expected operator at position " + std::to_string(pos));
                tokens.push_back(Token::lparen());
                ++depth;
                ++pos;
                // expectingOperand остаётся true
                continue;
            }

            // --- ')' -------------------------------------------------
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
                // expectingOperand остаётся false
                continue;
            }

            // --- '+', '*', '/' — всегда бинарные ---------------------
            if (c == '+' || c == '*' || c == '/') {
                if (expectingOperand)
                    throw std::invalid_argument(
                        "expected operand at position " + std::to_string(pos));
                tokens.push_back(Token::op(c, false));
                expectingOperand = true;
                ++pos;
                continue;
            }

            // --- '-' — унарный или бинарный по контексту -------------
            if (c == '-') {
                if (expectingOperand) {
                    tokens.push_back(Token::op('-', true));
                    // expectingOperand остаётся true
                }
                else {
                    tokens.push_back(Token::op('-', false));
                    expectingOperand = true;
                }
                ++pos;
                continue;
            }

            // --- всё остальное — недопустимый символ -----------------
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
};

// =========================================================================
//                             PostfixBuilder
// =========================================================================
//
// Классический shunting-yard на токенах. Вход структурно валиден
// (гарантирован Tokenizer), так что здесь только правила приоритетов.
// Унарный минус имеет наивысший приоритет и кладётся в стек без
// выталкивания чего-либо (это стандартное правило для префиксных
// операторов). Бинарные операторы выталкивают всё, что имеет
// приоритет >= своего.
//
class PostfixBuilder {
public:
    static std::vector<Token> build(const std::vector<Token>& infix) {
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
                    // унарный минус — высший приоритет, всегда пушим
                    opStack.push(t);
                }
                else {
                    // бинарный — снимаем всё с приоритетом >= своего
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

private:
    static int precedence(const Token& t) {
        if (t.isUnary()) return 3;              // унарный минус
        const char op = t.asOperator();
        if (op == '*' || op == '/') return 2;
        return 1;                                // +, - бинарные
    }
};

// =========================================================================
//                           ArithmeticExpression
// =========================================================================
//
// Фасад. В конструкторе: строка -> infix (Tokenizer) -> postfix
// (PostfixBuilder). Постфикс кэшируется, чтобы GetPostfix/Compute
// не пересчитывали shunting-yard каждый раз.
//
class ArithmeticExpression {
private:
    std::string        expression_;
    std::vector<Token> infix_;
    std::vector<Token> postfix_;

    static double applyOp(char op, double left, double right) {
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

public:
    explicit ArithmeticExpression(const std::string& src)
        : expression_(src)
    {
        infix_ = Tokenizer::tokenize(src);
        postfix_ = PostfixBuilder::build(infix_);
    }

    // Строковая форма постфикса: токены через пробел, унарный минус — '~'.
    // Примеры: "a b c * +", "a ~ b +", "2 3.14 +"
    std::string GetPostfix() const {
        std::string result;
        for (std::size_t i = 0; i < postfix_.size(); ++i) {
            if (i) result += ' ';
            result += postfix_[i].toString();
        }
        return result;
    }

    // Вектор токенов постфикса — типобезопасное представление.
    const std::vector<Token>& GetPostfixTokens() const {
        return postfix_;
    }

    // Вычисление. vars — пары (имя переменной, значение);
    // при дубликатах побеждает ПОСЛЕДНЕЕ присвоение.
    double Compute(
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
};

#endif
