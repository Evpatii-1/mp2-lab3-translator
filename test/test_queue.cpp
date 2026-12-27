#include "translator.h"
#include <gtest.h>

TEST(Queue, empty_by_default)
{
    Queue<int> q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(0u, q.size());
}

TEST(Queue, enqueue_increases_size)
{
    Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    EXPECT_EQ(2u, q.size());
}

TEST(Queue, fifo_order)
{
    Queue<int> q;
    for (int i = 0; i < 5; i++)
        q.enqueue(i);
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(i, q.dequeue());
}

TEST(Queue, front_returns_first)
{
    Queue<int> q;
    q.enqueue(10);
    q.enqueue(20);
    EXPECT_EQ(10, q.front());
}

TEST(Queue, interleaved_enqueue_dequeue_fifo)
{
    Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    EXPECT_EQ(1, q.dequeue());
    q.enqueue(3);
    EXPECT_EQ(2, q.dequeue());
    EXPECT_EQ(3, q.dequeue());
    EXPECT_TRUE(q.empty());
}

TEST(Queue, dequeue_empty_throws)
{
    Queue<int> q;
    ASSERT_ANY_THROW(q.dequeue());
}

TEST(Queue, front_empty_throws)
{
    Queue<int> q;
    ASSERT_ANY_THROW(q.front());
}
