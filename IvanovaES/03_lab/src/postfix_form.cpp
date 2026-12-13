#include "postfix_form.h"
#include "stack.h"
#include <iostream>
#include <stdexcept>

int PostfixForm::GetPriority(char op) const {
	switch (op) {
	case '+':
	case '-':
		return 1;
	case '*':
	case '/':
		return 2;
	case '(':
		return 0;
	default:
		return -1;
	}
}

PostfixForm::PostfixForm(const std::string& expr) {
	infix = expr;
	TStack<char> operators(infix.size() + 1);

	for (int i = 0; i < infix.length(); i++) {
		char current = infix[i];

		if (current == ' ') {
			continue;
		}

		if (current >= 'A' && current <= 'Z') {
			postfix += current;
		}

		else if (current == '(') {
			operators.Push(current);
		}

		else if (current == ')') {
			while (!operators.IsEmpty() && operators.Top() != '(') {
				postfix += operators.Top();
				operators.Pop();
			}

			if (operators.IsEmpty()) {
				throw std::invalid_argument("Mismatched parentheses");
			}

			operators.Pop();
		}

		else if (current == '+' || current == '-' ||
			current == '*' || current == '/') {

			while (!operators.IsEmpty() &&
				operators.Top() != '(' &&
				GetPriority(operators.Top()) >= GetPriority(current)) {

				postfix += operators.Top();
				operators.Pop();
			}

			operators.Push(current);
		}

		else {
			throw std::invalid_argument("Invalid character");
		}
	}

	while (!operators.IsEmpty()) {
		if (operators.Top() == '(') {
			throw std::invalid_argument("Mismatched parentheses");
		}

		postfix += operators.Top();
		operators.Pop();
	}
}

std::string PostfixForm::GetPostfix() const {
	return postfix;
}

void PostfixForm::SetOperandValue(
	std::vector<std::pair<char, double>>& operands) const {

	for (char current : postfix) {
		if (current >= 'A' && current <= 'Z') {
			bool found = false;

			for (const auto& operand : operands) {
				if (operand.first == current) {
					found = true;
					break;
				}
			}

			if (!found) {
				double value;

				std::cout << "¬ведите значение " << current << ": ";
				if (!(std::cin >> value)) {
					throw std::invalid_argument("Invalid operand value");
				}

				operands.push_back({ current, value });
			}
		}
	}
}


double PostfixForm::Calculate(const std::vector<std::pair<char, double>>& operands) const {
	TStack<double> numbers(postfix.length() + 1);
	
	for (char current : postfix) {
		if (current >= 'A' && current <= 'Z') {
			bool found = false;
			double value = 0;

			for (const auto& operand : operands) {
				if (operand.first == current) {
					value = operand.second;
					found = true;
					break;
				}
			}

			if (!found) {
				throw std::invalid_argument("Missing operand value");
			}

			numbers.Push(value);
		}

		else {
			if (numbers.IsEmpty()) {
				throw std::invalid_argument("Not enough operands");
			}

			double b = numbers.Top();
			numbers.Pop();

			if (numbers.IsEmpty()) {
				throw std::invalid_argument("Not enough operands");
			}

			double a = numbers.Top();
			numbers.Pop();

			double result = 0;

			switch (current) {
			case '+':
				result = a + b;
				break;
			case '-':
				result = a - b;
				break;
			case '*':
				result = a * b;
				break;
			case '/':
				if (b == 0) {
					throw std::invalid_argument("Division by zero");
				}
				result = a / b;
				break;
			default:
				throw std::invalid_argument("Invalid operator");
			}

			numbers.Push(result);
		}
	}

	if (numbers.IsEmpty()) {
		throw std::invalid_argument("Invalid expression");
	}

	double result = numbers.Top();
	numbers.Pop();

	if (!numbers.IsEmpty()) {
		throw std::invalid_argument("Invalid expression");
	}

	return result;
} 

	

