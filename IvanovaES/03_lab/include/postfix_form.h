#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <utility>

class PostfixForm {
private:
	std::string infix;
	std::string postfix;
	
	int GetPriority(char op) const;
public:
	PostfixForm(const std::string& expr);
	std::string GetPostfix() const;
	void SetOperandValue(std::vector<std::pair<char, double>>& operands) const;
	double Calculate(const std::vector<std::pair<char, double>>& operands) const;
};