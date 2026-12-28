// ------------------------------------------------------------
// Демонстрация работы класса ArithmeticExpression из командной
// строки: ввод выражения -> вывод постфикса -> ввод переменных
// -> вывод результата. Любая ошибка (валидация выражения,
// нехватка/некорректность переменных, деление на ноль,
// исключения из Stack<T>) перехватывается, печатается
// сообщение и программа завершается.
// ------------------------------------------------------------

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <utility>
#include <stdexcept>
#include <cctype>

#include "postfix_form.h"


// Строгий разбор вещественного числа: токен должен полностью
// состоять из записи одного double (иначе — исключение).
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

// --------------------------------------------------------------
int main() {
    try {
        // ---------- Шаг 1: ввод выражения ------------------
        std::cout << "Enter an expression (letters, + - * / and parens):\n";
        std::string expr;
        if (!std::getline(std::cin, expr)) {
            std::cerr << "Error: failed to read expression\n";
            return 1;
        }
        if (expr.empty()) {
            std::cerr << "Error: empty expression\n";
            return 1;
        }

        // ---------- Шаг 2: валидация и постфикс ------------
        ArithmeticExpression ae(expr);   // бросит invalid_argument при ошибке
        std::cout << "Postfix form: " << ae.GetPostfix() << "\n";

        // ---------- Шаг 3: ввод переменных ------------------
        std::set<char> needed;
        for (char c : expr) {
            if (ArithmeticExpression::isLetter(c)) needed.insert(c);
        }

        std::cout << "Variables in expression:";
        for (char c : needed) std::cout << " " << c;
        std::cout << "\n";
        std::cout << "Enter values as pairs 'letter number' "
            "(separated by space or newline):\n";

        std::vector<std::pair<char, double>> vars;
        std::set<char> assigned;
        std::string token;

        while (assigned.size() < needed.size()) {
            // --- читаем токен-букву ---
            if (!(std::cin >> token)) {
                std::cerr << "Error: not enough variables provided "
                    "(missing: ";
                for (char c : needed)
                    if (!assigned.count(c)) std::cerr << c << " ";
                std::cerr << ")\n";
                return 1;
            }
            if (token.size() != 1 || !ArithmeticExpression::isLetter(token[0])) {
                std::cerr << "Error: expected a single letter token, got '"
                    << token << "' "
                    "(letter and number must be separated by whitespace)\n";
                return 1;
            }
            const char var = token[0];

            // --- читаем токен-число ---
            std::string numToken;
            if (!(std::cin >> numToken)) {
                std::cerr << "Error: expected a number after '" << var << "'\n";
                return 1;
            }
            const double val = parseNumber(numToken);

            vars.push_back({ var, val });
            if (needed.count(var)) assigned.insert(var);
        }

        // ---------- Шаг 4: вычисление ----------------------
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
