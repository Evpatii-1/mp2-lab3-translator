#include "translator.h"
#include <gtest.h>

TEST(Stack, empty_by_default)
{
    Stack<int> s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(0u, s.size());
}

TEST(Stack, push_increases_size)
{
    Stack<int> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(2u, s.size());
}

TEST(Stack, top_returns_last)
{
    Stack<int> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(2, s.top());
}

TEST(Stack, pop_returns_last_and_removes)
{
    Stack<int> s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(2, s.pop());
    EXPECT_EQ(1u, s.size());
    EXPECT_EQ(1, s.top());
}

TEST(Stack, pop_empty_throws)
{
    Stack<int> s;
    ASSERT_ANY_THROW(s.pop());
}

TEST(Stack, top_empty_throws)
{
    Stack<int> s;
    ASSERT_ANY_THROW(s.top());
}

TEST(Stack, lifo_order)
{
    Stack<int> s;
    for (int i = 0; i < 5; i++)
        s.push(i);
    for (int i = 4; i >= 0; i--)
        EXPECT_EQ(i, s.pop());
}
