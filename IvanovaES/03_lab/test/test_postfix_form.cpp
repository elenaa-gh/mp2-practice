#include "postfix_form.h"
#include <gtest/gtest.h>


namespace {
    using Operands = std::vector<std::pair<char, double>>;

    Operands MakeOperands(
        std::initializer_list<std::pair<char, double>> xs) {
        return std::vector<std::pair<char, double>>(xs);
    }
}

TEST(PostfixForm, can_create_postfix_form)
{
    ASSERT_NO_THROW(PostfixForm pf("A+B"));
}

TEST(PostfixForm, can_return_postfix_form)
{
    PostfixForm pf("A+B");
    EXPECT_EQ("AB+", pf.GetPostfix());
}

TEST(PostfixForm, can_calculate_addition)
{
    PostfixForm pf("A+B");
    auto ops = MakeOperands({ {'A', 2.0}, {'B', 3.0} });
    EXPECT_DOUBLE_EQ(5.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_subtraction)
{
    PostfixForm pf("A-B");
    auto ops = MakeOperands({ {'A', 8.0}, {'B', 3.0} });
    EXPECT_DOUBLE_EQ(5.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_multiplication)
{
    PostfixForm pf("A*B");
    auto ops = MakeOperands({ {'A', 4.0}, {'B', 3.0} });
    EXPECT_DOUBLE_EQ(12.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_division)
{
    PostfixForm pf("A/B");
    auto ops = MakeOperands({ {'A', 10.0}, {'B', 2.0} });
    EXPECT_DOUBLE_EQ(5.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_operator_priority)
{
    PostfixForm pf("A+B*C");
    auto ops = MakeOperands({ {'A', 2.0}, {'B', 3.0}, {'C', 4.0}});
    EXPECT_DOUBLE_EQ(14.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_parentheses)
{
    PostfixForm pf("(A+B)*C");
    auto ops = MakeOperands({{'A', 2.0}, {'B', 3.0}, {'C', 4.0}});
    EXPECT_DOUBLE_EQ(20.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_nested_parentheses)
{
    PostfixForm pf("(A+(B*C))");
    auto ops = MakeOperands({{'A', 2.0}, {'B', 3.0}, {'C', 4.0}});
    EXPECT_DOUBLE_EQ(14.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_several_operations)
{
    PostfixForm pf("A+B/C-D");
    auto ops = MakeOperands({{'A', 10.0}, {'B', 6.0}, {'C', 2.0}, {'D', 3.0}});
    EXPECT_DOUBLE_EQ(10.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_repeated_operand)
{
    PostfixForm e("A+A");
    auto ops = MakeOperands({ {'A', 5.0} });
    EXPECT_DOUBLE_EQ(10.0, e.Calculate(ops));
}

TEST(PostfixForm, can_calculate_decimal_numbers)
{
    PostfixForm pf("A+B");
    auto ops = MakeOperands({ {'A', 2.5}, {'B', 1.5} });
    EXPECT_DOUBLE_EQ(4.0, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_division_with_decimal_result)
{
    PostfixForm pf("A/B");
    auto ops = MakeOperands({ {'A', 5.0}, {'B', 2.0} });
    EXPECT_DOUBLE_EQ(2.5, pf.Calculate(ops));
}

TEST(PostfixForm, can_calculate_expression_with_left_associativity)
{
    PostfixForm pf("A/B/C");
    auto ops = MakeOperands({
        {'A', 8.0}, {'B', 4.0}, {'C', 2.0}});
    EXPECT_DOUBLE_EQ(1.0, pf.Calculate(ops));
}

TEST(PostfixForm, throws_when_divide_by_zero)
{
    PostfixForm pf("A/B");
    auto ops = MakeOperands({ {'A', 5.0}, {'B', 0.0} });
    ASSERT_ANY_THROW(pf.Calculate(ops));

}

TEST(PostfixForm, throws_when_operand_value_is_missing)
{
    PostfixForm e("A+B");
    auto ops = MakeOperands({ {'A', 2.0} });
    ASSERT_THROW(e.Calculate(ops), std::invalid_argument);
}

TEST(PostfixForm, throws_when_expression_contains_invalid_character)
{
    ASSERT_THROW(PostfixForm("A+1"), std::invalid_argument);
}

TEST(PostfixForm, throws_when_parentheses_are_mismatched)
{
    ASSERT_THROW(PostfixForm("(A+B"), std::invalid_argument);
}





