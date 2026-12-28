// Иванков М. И. (c)
// Специально для лабораторной работы на курсе ФИИТ ИИТММ ННГУ

#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <utility>

#include "stack.h"



class ArithmeticExpression {
private:
    std::string expression;

    // --- Вспомогательные проверки символов -------------------------
    static bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    }
    static int precedence(char op) {
        if (op == '*' || op == '/') return 2;
        if (op == '+' || op == '-') return 1;
        return 0;
    }

    // --- Применение оператора -------------------------------------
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
        throw std::runtime_error("unknown operator");
    }

    // --- Валидация строки конечным автоматом ---------------------
    static bool isValid(const std::string& s) {
        if (s.empty()) return false;

        enum State { START, EXPECT_OPERAND, EXPECT_OPERATOR_OR_RBRACE };
        State st = START;
        int depth = 0;

        for (char c : s) {
            if (st == START || st == EXPECT_OPERAND) {
                if (isLetter(c)) {
                    st = EXPECT_OPERATOR_OR_RBRACE;
                } else if (c == '(') {
                    ++depth;
                    st = EXPECT_OPERAND;   // допускает вложенные скобки и ((a))
                } else {
                    return false;          // знак, ')' или мусор там, где ждём операнд
                }
            } else { // EXPECT_OPERATOR_OR_RBRACE
                if (isOperator(c)) {
                    st = EXPECT_OPERAND;
                } else if (c == ')') {
                    if (depth == 0) return false;
                    --depth;
                    st = EXPECT_OPERATOR_OR_RBRACE; // можно снова ')' или знак
                } else {
                    return false;          // буква, '(' или мусор после операнда
                }
            }
        }

        return st == EXPECT_OPERATOR_OR_RBRACE && depth == 0;
    }

public:
    // --- Вспомогательные проверки символов -------------------------
    static bool isLetter(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }

    // --- Конструктор ---------------------------------------------
    explicit ArithmeticExpression(const std::string& src) {
        if (!isValid(src))
            throw std::invalid_argument("invalid expression: \"" + src + "\"");
        expression = src;
    }

    // --- Постфиксная форма ---------------------------------------
    std::string GetPostfix() const {
        // Верхняя граница одновременно присутствующих в стеке
        // символов <= длине выражения.
        const std::size_t cap = expression.length() + 1;
        Stack<char> opStack(cap);
        Stack<char> outStack(cap);

        for (char c : expression) {
            if (isLetter(c)) {
                outStack.push(c);
            } else if (c == '(') {
                opStack.push(c);
            } else if (c == ')') {
                // вычерпываем всё до ближайшей '(' в outStack
                while (!opStack.is_empty() && opStack.top() != '(') {
                    outStack.push(opStack.top());
                    opStack.pop();
                }
                if (opStack.is_empty())
                    throw std::logic_error("mismatched parentheses");
                opStack.pop();                       // выбрасываем '('
            } else if (isOperator(c)) {
                // снимаем "созревшие" знаки не ниже приоритета
                while (!opStack.is_empty() && opStack.top() != '(' &&
                       precedence(opStack.top()) >= precedence(c)) {
                    outStack.push(opStack.top());
                    opStack.pop();
                }
                opStack.push(c);
            } else {
                throw std::logic_error("unexpected character");
            }
        }

        while (!opStack.is_empty()) {
            if (opStack.top() == '(')
                throw std::logic_error("mismatched parentheses");
            outStack.push(opStack.top());
            opStack.pop();
        }

        // outStack хранит токены в прямом порядке, но LIFO отдаст их в обратном
        std::string tmp;
        tmp.reserve(outStack.is_empty() ? 0 : expression.length());
        while (!outStack.is_empty()) {
            tmp.push_back(outStack.top());
            outStack.pop();
        }
        std::reverse(tmp.begin(), tmp.end());
        return tmp;
    }

    // --- Вычисление ----------------------------------------------
    double Compute(const std::vector<std::pair<char, double>>& vars) const {
        const std::string postfix = GetPostfix();
        const std::size_t cap = postfix.length() + 1;

        Stack<char>   tokenStack(cap);
        Stack<double> valueStack(cap);

        // Загружаем постфикс в tokenStack с конца: тогда top() будет
        // отдавать токены в исходном (левом) порядке.
        for (auto it = postfix.rbegin(); it != postfix.rend(); ++it)
            tokenStack.push(*it);

        while (!tokenStack.is_empty()) {
            const char c = tokenStack.top();
            tokenStack.pop();

            if (isLetter(c)) {
                // Ищем переменную с конца: при дубликатах побеждает
                // последнее присвоенное значение.
                bool found = false;
                for (auto it = vars.rbegin(); it != vars.rend(); ++it) {
                    if (it->first == c) {
                        valueStack.push(it->second);
                        found = true;
                        break;                // первый найденный с конца = последний в vars
                    }
                }
                if (!found)
                    throw std::runtime_error(std::string("undefined variable: ") + c);
            }
            else if (isOperator(c)) {
                if (valueStack.is_empty())
                    throw std::logic_error("malformed postfix: no right operand");
                const double right = valueStack.top();
                valueStack.pop();

                if (valueStack.is_empty())
                    throw std::logic_error("malformed postfix: no left operand");
                const double left = valueStack.top();
                valueStack.pop();

                valueStack.push(applyOp(c, left, right));
            }
            else {
                throw std::logic_error("unexpected character in postfix");
            }
        }

        if (valueStack.is_empty())
            throw std::logic_error("malformed postfix: empty result");
        return valueStack.top();
    }
};
