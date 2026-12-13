#include <iostream>
#include "postfix_form.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    try {
        std::string expr;
        std::cout << "Введите выражение: ";
        std::getline(std::cin, expr);

        PostfixForm postfix(expr);

        std::vector<std::pair<char, double>> operands;

        postfix.SetOperandValue(operands);

        std::cout << "Постфиксная форма: "
            << postfix.GetPostfix() << '\n';

        std::cout << "Результат: "
            << postfix.Calculate(operands) << '\n';
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << '\n';
    }

    return 0;
}

