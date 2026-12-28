// main.cpp
// ------------------------------------------------------------
// Демонстрация расширенной версии ArithmeticExpression:
//   - многосимвольные имена переменных (x1, value_of_a, ...)
//   - числа прямо в выражении (2, 3.14, 1e10, ...)
//   - унарный минус (-a, -(a+b), a*-b)
//   - пробелы в выражении допускаются
//
// Сценарий:
//   1) ввод выражения
//   2) вывод постфиксной формы (токены через пробел, унарный минус = '~')
//   3) запрос значений ТОЛЬКО для тех переменных, которые встречаются
//      в выражении (числа уже в выражении — их значения вводить не надо)
//   4) вывод результата
//
// При любой ошибке печатается сообщение и программа завершается.
// ------------------------------------------------------------

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <utility>
#include <stdexcept>

#include "postfix_form.h"

// ------------------------------------------------------------
// Проверка, что строка — корректное имя переменной:
// первая буква — латинская, далее буквы / цифры / подчёркивания.
// (Тот же критерий, что и в Tokenizer.)
// ------------------------------------------------------------
static bool isValidVariableName(const std::string& s) {
    if (s.empty()) return false;
    auto isLetter = [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        };
    auto isDigit = [](char c) {
        return c >= '0' && c <= '9';
        };
    if (!isLetter(s[0])) return false;
    for (std::size_t i = 1; i < s.size(); ++i) {
        char c = s[i];
        if (!isLetter(c) && !isDigit(c) && c != '_')
            return false;
    }
    return true;
}

// ------------------------------------------------------------
// Строгий разбор вещественного числа: токен должен целиком
// быть записью одного double (иначе — исключение).
// ------------------------------------------------------------
static double parseNumber(const std::string& s) {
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

// ------------------------------------------------------------
int main() {
    try {
        // ---------- Шаг 1: ввод выражения ----------
        std::cout << "Enter an expression "
            "(variables, numbers, + - * /, parens, unary -):\n";
        std::string expr;
        if (!std::getline(std::cin, expr)) {
            std::cerr << "Error: failed to read expression\n";
            return 1;
        }
        if (expr.empty()) {
            std::cerr << "Error: empty expression\n";
            return 1;
        }

        // ---------- Шаг 2: валидация + постфикс ----------
        ArithmeticExpression ae(expr);   // invalid_argument при ошибке
        std::cout << "Postfix form: " << ae.GetPostfix() << "\n";

        // ---------- Шаг 3: собираем список нужных переменных ----------
        // Идём по токенам постфикса — берём только имена переменных.
        // Числовые литералы не запрашиваем: они уже в выражении.
        std::set<std::string> needed;
        const std::vector<Token> postfixTokens = ae.GetPostfixTokens();
        for (const Token& t : postfixTokens) {
            if (t.isVariable()) needed.insert(t.asVariable());
        }

        std::vector<std::pair<std::string, double>> vars;

        if (needed.empty()) {
            std::cout << "Expression contains no variables.\n";
        }
        else {
            std::cout << "Variables in expression:";
            for (const auto& name : needed) std::cout << " " << name;
            std::cout << "\n";
            std::cout << "Enter values as pairs 'name number' "
                "(separated by whitespace):\n";

            std::set<std::string> assigned;

            while (assigned.size() < needed.size()) {
                // --- токен-имя ---
                std::string var;
                if (!(std::cin >> var)) {
                    std::cerr << "Error: not enough variables provided "
                        "(missing:";
                    for (const auto& name : needed)
                        if (!assigned.count(name)) std::cerr << " " << name;
                    std::cerr << ")\n";
                    return 1;
                }
                if (!isValidVariableName(var)) {
                    std::cerr << "Error: expected a variable name, got '"
                        << var << "'\n";
                    return 1;
                }
                if (!needed.count(var)) {
                    std::cerr << "Error: variable '" << var
                        << "' is not used in the expression\n";
                    return 1;
                }

                // --- токен-значение ---
                std::string numToken;
                if (!(std::cin >> numToken)) {
                    std::cerr << "Error: expected a number after '"
                        << var << "'\n";
                    return 1;
                }
                const double val = parseNumber(numToken);

                vars.push_back({ var, val });
                assigned.insert(var);
            }
        }

        // ---------- Шаг 4: вычисление ----------
        const double result = ae.Compute(vars);
        std::cout << "Result: " << result << "\n";
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Invalid expression: " << e.what() << "\n";
        return 1;
    }
    catch (const std::runtime_error& e) {
        std::cerr << "Runtime error: " << e.what() << "\n";
        return 1;
    }
    catch (const std::overflow_error& e) {
        std::cerr << "Stack overflow: " << e.what() << "\n";
        return 1;
    }
    catch (const std::underflow_error& e) {
        std::cerr << "Stack underflow: " << e.what() << "\n";
        return 1;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}