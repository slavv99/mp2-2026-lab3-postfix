// òåñòû äëÿ ñòåêà

#include "stack.h"
#include <gtest.h>

TEST(TStack, new_stack_is_empty)
{
    TStack<int> s;
    EXPECT_TRUE(s.IsEmpty());
    EXPECT_EQ(0u, s.Size());
}

TEST(TStack, throws_when_capacity_is_zero)
{
    EXPECT_ANY_THROW(TStack<int> s(0));
}

TEST(TStack, pop_returns_elements_in_reverse_order)
{
    TStack<int> s;
    s.Push(1);
    s.Push(2);
    EXPECT_EQ(2, s.Pop());
    EXPECT_EQ(1, s.Pop());
}

TEST(TStack, top_does_not_remove_element)
{
    TStack<int> s;
    s.Push(5);
    EXPECT_EQ(5, s.Top());
    EXPECT_EQ(1u, s.Size());   
}

TEST(TStack, throws_on_pop_and_top_of_empty_stack)
{
    TStack<int> s;
    EXPECT_ANY_THROW(s.Pop());
    EXPECT_ANY_THROW(s.Top());
}

TEST(TStack, grows_when_full)
{
    TStack<int> s(1);
    for (int i = 0; i<100; i++)
        s.Push(i);
    EXPECT_EQ(100u, s.Size());
    EXPECT_EQ(99, s.Top());
}

TEST(TStack, can_push_own_top_when_full)
{
    TStack<int> s(1);
    s.Push(7);
    s.Push(s.Top());
    EXPECT_EQ(7, s.Pop());
    EXPECT_EQ(7, s.Pop());
}

TEST(TStack, clear_removes_all_elements)
{
    TStack<int> s;
    s.Push(1);
    s.Clear();
    EXPECT_TRUE(s.IsEmpty());
}

TEST(TStack, copy_is_independent)
{
    TStack<int> a;
    a.Push(1);
    TStack<int> b(a), c;
    c = a;
    a.Pop();
    a.Push(2);
    EXPECT_EQ(1, b.Top());
    EXPECT_EQ(1, c.Top());
}
