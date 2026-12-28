#ifndef POSTFIX_FORM_H__MIKLE
#define POSTFIX_FORM_H__MIKLE

// Иванков М. И. (c)
// Специально для лабораторной работы на курсе ФИИТ ИИТММ ННГУ

#include <string>
#include <utility>
#include <vector>

// =========================================================================
//                                   Token
// =========================================================================
//
// Один атомарный элемент выражения: число, имя переменной, оператор или
// скобка. Унарный минус хранится как Operator('-', true) и в строковой
// нотации (toString) выводится как '~', чтобы не путать его с бинарным.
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

    explicit Token(Kind kind);

public:
    // Default ctor требуется Stack<Token> (new T[capacity]).
    // Полученный «пустой» токен не предназначен для использования.
    Token();

    static Token number(double value);
    static Token variable(const std::string& name);
    static Token op(char op, bool unary);
    static Token lparen();
    static Token rparen();

    // Геттеры вида.
    Kind kind()       const { return kind_; }
    bool isNumber()   const { return kind_ == Kind::Number; }
    bool isVariable() const { return kind_ == Kind::Variable; }
    bool isOperator() const { return kind_ == Kind::Operator; }
    bool isLParen()   const { return kind_ == Kind::LParen; }
    bool isRParen()   const { return kind_ == Kind::RParen; }
    bool isUnary()    const { return kind_ == Kind::Operator && unary_; }

    // Геттеры значения с проверкой вида токена.
    double asNumber() const;
    const std::string& asVariable() const;
    char asOperator() const;

    // Человекочитаемое представление. Унарный минус выводится как '~'.
    std::string toString() const;
};

// =========================================================================
//                           ArithmeticExpression
// =========================================================================
//
// Строит постфиксную форму выражения и вычисляет её по значениям переменных.
// После конструирования хранится только готовая постфиксная форма.
//
class ArithmeticExpression {
private:
    std::vector<Token> postfix_;

public:
    // Бросает std::invalid_argument, если выражение лексически или
    // структурно некорректно.
    explicit ArithmeticExpression(const std::string& src);

    // Строковая форма постфикса: токены через пробел, унарный минус — '~'.
    // Примеры: "a b c * +", "a ~ b +", "2 3.14 +".
    std::string GetPostfix() const;

    // Вектор токенов постфикса — типобезопасное представление.
    const std::vector<Token>& GetPostfixTokens() const;

    // Вычисление. vars — пары (имя переменной, значение);
    // при дубликатах побеждает ПОСЛЕДНЕЕ присвоение.
    double Compute(
        const std::vector<std::pair<std::string, double>>& vars) const;
};

#endif
