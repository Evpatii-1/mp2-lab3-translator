#include "translator.h"
#include <gtest.h>

TEST(Translator, simple_no_parens)
{
    EXPECT_EQ("a b +", Translator::ToRPN("a+b"));
}

TEST(Translator, precedence_mul_over_add)
{
    EXPECT_EQ("a b c * +", Translator::ToRPN("a+b*c"));
}

TEST(Translator, precedence_left_assoc)
{
    EXPECT_EQ("a b * c *", Translator::ToRPN("a*b*c"));
}

TEST(Translator, parentheses_override)
{
    EXPECT_EQ("a b c + *", Translator::ToRPN("a*(b+c)"));
}

TEST(Translator, nested_parens)
{
    EXPECT_EQ("a b c - d e + * +", Translator::ToRPN("a+(b-c)*(d+e)"));
}

TEST(Translator, mismatched_close_throws)
{
    ASSERT_ANY_THROW(Translator::Translate("a+b)"));
}

TEST(Translator, mismatched_open_throws)
{
    ASSERT_ANY_THROW(Translator::Translate("(a+b"));
}

TEST(Translator, eval_numbers)
{
    EXPECT_EQ(14, Translator::Evaluate("2+3*4"));
}

TEST(Translator, eval_with_parens)
{
    EXPECT_EQ(20, Translator::Evaluate("(2+3)*4"));
}

TEST(Translator, eval_with_vars)
{
    map<char,int> vars = {{'a',2},{'b',3},{'c',4}};
    EXPECT_EQ(14, Translator::Evaluate("a+b*c", vars));
}

TEST(Translator, eval_div_by_zero_throws)
{
    ASSERT_ANY_THROW(Translator::Evaluate("1/0"));
}

TEST(Translator, eval_undefined_var_throws)
{
    ASSERT_ANY_THROW(Translator::Evaluate("a+1"));
}
