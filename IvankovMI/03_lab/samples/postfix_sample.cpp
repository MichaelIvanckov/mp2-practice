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


// --------------------------------------------------------------
static bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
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
            if (isLetter(c)) needed.insert(c);
        }

        std::cout << "Variables in expression:";
        for (char c : needed) std::cout << " " << c;
        std::cout << "\n";
        std::cout << "Enter values as pairs 'letter number' "
            "(separated by space or newline):\n";

        std::vector<std::pair<char, double>> vars;
        std::set<char> assigned;

        while (assigned.size() < needed.size()) {
            char var;
            if (!(std::cin >> var)) {
                std::cerr << "Error: not enough variables provided "
                    "(missing: ";
                for (char c : needed)
                    if (!assigned.count(c)) std::cerr << c << " ";
                std::cerr << ")\n";
                return 1;
            }
            if (!isLetter(var)) {
                std::cerr << "Error: expected a letter, got '" << var << "'\n";
                return 1;
            }

            double val;
            if (!(std::cin >> val)) {
                std::cerr << "Error: expected a number after '" << var << "'\n";
                return 1;
            }

            vars.push_back({ var, val });
            if (needed.count(var)) assigned.insert(var);
            // Лишние переменные (не входящие в выражение) тоже принимаем,
            // но они не влияют на условие остановки цикла и не считаются
            // «покрытыми» — Compute их просто проигнорирует.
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