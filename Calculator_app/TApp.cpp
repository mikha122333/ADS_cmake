// Copyright 2026 Ryabov M

#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include <cstdlib>
#include <utility>
#include "../Calculator_lib/TCalculator.h"
#include"../Calculator_app/TApp.h"

void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double get_value(const Vector<std::pair<char,
    double>>& assigned, char name, bool& found) {
    for (size_t i = 0; i < assigned.size(); ++i) {
        if (assigned[i].first == name) {
            found = true;
            return assigned[i].second;
        }
    }
    found = false;
    return 0.0;
}

int main() {
    std::string expr;
    std::unique_ptr<Expression> work;

    system("cls");
    while (true) {
        std::cout << "Enter expression: ";
        std::getline(std::cin, expr);
        if (expr.empty()) continue;
        try {
            work = std::make_unique<Expression>(expr);
            break;
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    Vector<char> needed;
    work->variables_needed(needed);
    Vector<std::pair<char, double>> assigned;

    while (true) {
        system("cls");
        std::cout << "========================================\n";
        std::cout << " Expression: " << expr << "\n";
        std::cout << "========================================\n";

        if (needed.size() == 0) {
            std::cout << " (No variables needed)\n";
        } else {
            std::cout << " Variables:\n";
            for (size_t i = 0; i < needed.size(); ++i) {
                bool found = false;
                double val = get_value(assigned, needed[i], found);
                std::cout << "   " << needed[i] << " = ";
                if (found) std::cout << val;
                else       std::cout << "(not set)";
                std::cout << "\n";
            }
        }

        std::cout << "\n 1) Change expression\n";
        std::cout << " 2) Enter variables\n";
        std::cout << " 3) Calculate\n";
        std::cout << " 0) Exit\n";
        std::cout << "========================================\n";
        std::cout << " Choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            clear_input();
            continue;
        }
        clear_input();

        if (choice == 0) break;

        if (choice == 1) {
            system("cls");
            std::cout << "New expression: ";
            std::string new_expr;
            std::getline(std::cin, new_expr);
            if (new_expr.empty()) continue;
            try {
                std::unique_ptr<Expression> fresh =
                    std::make_unique<Expression>(new_expr);
                work = std::move(fresh);
                expr = new_expr;

                needed = Vector<char>();
                work->variables_needed(needed);
                assigned = Vector<std::pair<char, double>>();
            }
            catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
                std::cout << "Press Enter to continue...";
                std::cin.get();
            }
        }

        if (choice == 2) {
            if (needed.size() == 0) {
                std::cout <<
                    "\n No variables needed for this expression. Press Enter";
                std::cin.get();
                continue;
            }

            system("cls");
            std::cout << "Enter values (leave empty to keep old value):\n\n";

            for (size_t i = 0; i < needed.size(); ++i) {
                bool found = false;
                double old_val = get_value(assigned, needed[i], found);

                while (true) {
                    std::cout << "   " << needed[i] << " = ";
                    if (found) std::cout << "[" << old_val << "] ";

                    std::string input;
                    std::getline(std::cin, input);

                    if (input.empty()) {
                        if (found) break;
                        std::cout <<
                            "   (Value required, please enter a number)\n";
                        continue;
                    }

                    try {
                        double v = std::stod(input);
                        bool updated = false;
                        for (size_t j = 0; j < assigned.size(); ++j) {
                            if (assigned[j].first == needed[i]) {
                                assigned[j].second = v;
                                updated = true;
                                break;
                            }
                        }
                        if (!updated) assigned.push_back({ needed[i], v });

                        work->user_const_input(needed[i], v);
                        break;
                    }
                    catch (...) {
                        std::cout << "   Invalid number. Try again.\n";
                    }
                }
            }
            std::cout << "\n Variables updated. Press Enter...";
            std::cin.get();
        }

        if (choice == 3) {
            bool all_set = true;
            for (size_t i = 0; i < needed.size(); ++i) {
                bool found = false;
                get_value(assigned, needed[i], found);
                if (!found) {
                    all_set = false; break;
                }
            }

            if (needed.size() > 0 && !all_set) {
                std::cout << "\n Warning: Some variables are not se";
                std::cout << "t(they will be treated as 0).\n";
                std::cout << " Calculate anyway? (1 - Yes, 0 - No): ";
                int conf;
                if (!(std::cin >> conf) || conf != 1) {
                    clear_input();
                    continue;
                }
                clear_input();
            }

            system("cls");
            std::cout << "========================================\n";
            std::cout << " Expression: " << expr << "\n";
            std::cout << "========================================\n\n";

            try {
                std::cout << " Result: " << work->calculate() << "\n";
            }
            catch (const std::exception& e) {
                std::cout << " Error: " << e.what() << "\n";
            }

            std::cout << "\n Press Enter to return to menu...";
            std::cin.get();
        }
    }
    return 0;
}
