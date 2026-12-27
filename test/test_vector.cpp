#include "translator.h"
#include <gtest.h>

TEST(Vector, can_create_empty)
{
    Vector<int> v;
    ASSERT_NO_THROW(v);
    EXPECT_EQ(0u, v.size());
}

TEST(Vector, can_create_with_size)
{
    Vector<int> v(5);
    EXPECT_EQ(5u, v.size());
}

TEST(Vector, set_get_element)
{
    Vector<int> v(3);
    v[0] = 10;
    v[1] = 20;
    EXPECT_EQ(10, v[0]);
    EXPECT_EQ(20, v[1]);
}

TEST(Vector, at_throws_out_of_range)
{
    Vector<int> v(3);
    ASSERT_ANY_THROW(v.at(5));
}

TEST(Vector, push_pop_back)
{
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    EXPECT_EQ(2u, v.size());
    EXPECT_EQ(2, v.back());
    v.pop_back();
    EXPECT_EQ(1u, v.size());
    EXPECT_EQ(1, v.back());
}

TEST(Vector, pop_empty_throws)
{
    Vector<int> v;
    ASSERT_ANY_THROW(v.pop_back());
}

TEST(Vector, copied_equal_to_source)
{
    Vector<int> v(3);
    for (size_t i = 0; i < 3; i++)
        v[i] = i;
    Vector<int> c(v);
    EXPECT_TRUE(c == v);
}

TEST(Vector, copy_has_own_memory)
{
    Vector<int> v(3);
    v[0] = 1;
    Vector<int> c(v);
    c[0] = 99;
    EXPECT_NE(v[0], c[0]);
}

TEST(Vector, assign_changes_size)
{
    Vector<int> a(3), b(7);
    b = a;
    EXPECT_EQ(3u, b.size());
}

TEST(Vector, not_equal_sizes)
{
    Vector<int> a(3), b(4);
    EXPECT_TRUE(a != b);
}
