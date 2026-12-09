// Copyright 2026 Ryabov M

#include <gtest/gtest.h>
#include<string>

// #define CHECK_BRECKETS_TESTS
// #define STACK_ON_LIST_TESTS

#ifdef CHECK_BRECKETS_TESTS
#include "../lib_easy_example/easy_example.h"
#endif

#ifdef STACK_ON_LIST_TESTS
#include"../Stack_on_List_lib/TStack_on_List.h"
#endif

#ifdef CHECK_BRECKETS_TESTS

TEST(test_check_br, test_easy_good) {
    std::string tmp1 = "()";
    std::string tmp2 = "[]";
    std::string tmp3 = "{}";
    EXPECT_TRUE(check_breckets(tmp1));
    EXPECT_TRUE(check_breckets(tmp2));
    EXPECT_TRUE(check_breckets(tmp3));
}

TEST(test_check_br, test_easy_bad) {
    std::string tmp1 = "())";
    std::string tmp2 = "[]]";
    std::string tmp3 = "{}}";
    EXPECT_FALSE(check_breckets(tmp1));
    EXPECT_FALSE(check_breckets(tmp2));
    EXPECT_FALSE(check_breckets(tmp3));
}

TEST(test_check_br, test_easy_bad_2) {
    std::string tmp1 = "(()";
    std::string tmp2 = "[[]";
    std::string tmp3 = "{{}";
    EXPECT_FALSE(check_breckets(tmp1));
    EXPECT_FALSE(check_breckets(tmp2));
    EXPECT_FALSE(check_breckets(tmp3));
}

TEST(test_check_br, test_easy_good_2) {
    std::string tmp1 = "({[]})";
    std::string tmp2 = "[{()}]";
    std::string tmp3 = "{[()]}";
    EXPECT_TRUE(check_breckets(tmp1));
    EXPECT_TRUE(check_breckets(tmp2));
    EXPECT_TRUE(check_breckets(tmp3));
}

TEST(test_check_br, test_easy_bad_3) {
    std::string tmp1 = "{()";
    std::string tmp2 = "[])";
    std::string tmp3 = "[{}]]";
    EXPECT_FALSE(check_breckets(tmp1));
    EXPECT_FALSE(check_breckets(tmp2));
    EXPECT_FALSE(check_breckets(tmp3));
}

#endif

#ifdef STACK_ON_LIST_TESTS
TEST(StackOnListTest, CtorAndEmpty) {
    Stack_on_List<int> s;
    EXPECT_TRUE(s.is_empty());
}

TEST(StackOnListTest, TopOnEmptyThrows) {
    Stack_on_List<int> s;
    EXPECT_ANY_THROW(s.top());
}

TEST(StackOnListTest, PopOnEmptyThrows) {
    Stack_on_List<int> s;
    EXPECT_THROW(s.pop(), std::logic_error);
    EXPECT_TRUE(s.is_empty());
}

TEST(StackOnListTest, PushPopLifo) {
    Stack_on_List<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_EQ(s.pop(), 3);
    EXPECT_EQ(s.pop(), 2);
    EXPECT_EQ(s.pop(), 1);
    EXPECT_TRUE(s.is_empty());
}

TEST(StackOnListTest, TopIsNewest) {
    Stack_on_List<int> s;
    s.push(10);
    s.push(20);
    s.push(30);

    EXPECT_EQ(s.top(), 30);
    s.pop();
    EXPECT_EQ(s.top(), 20);
    s.pop();
    EXPECT_EQ(s.top(), 10);
}

TEST(StackOnListTest, TopDoesNotPop) {
    Stack_on_List<int> s;
    s.push(7);
    EXPECT_EQ(s.top(), 7);
    EXPECT_EQ(s.top(), 7);
    EXPECT_FALSE(s.is_empty());
    EXPECT_EQ(s.pop(), 7);
}

TEST(StackOnListTest, TopReturnsReference) {
    Stack_on_List<int> s;
    s.push(1);
    s.push(2);
    s.top() = 100;
    EXPECT_EQ(s.pop(), 100);
    EXPECT_EQ(s.pop(), 1);
}

TEST(StackOnListTest, CopyConstructorPreservesOrder) {
    Stack_on_List<int> a;
    a.push(1);
    a.push(2);
    a.push(3);

    Stack_on_List<int> b(a);

    EXPECT_EQ(b.pop(), 3);
    EXPECT_EQ(b.pop(), 2);
    EXPECT_EQ(b.pop(), 1);
    EXPECT_TRUE(b.is_empty());
    EXPECT_FALSE(a.is_empty());
    EXPECT_EQ(a.pop(), 3);
    EXPECT_EQ(a.pop(), 2);
    EXPECT_EQ(a.pop(), 1);
}

TEST(StackOnListTest, CopyIsIndependent) {
    Stack_on_List<int> a;
    a.push(1);
    a.push(2);

    Stack_on_List<int> b(a);
    a.push(3);

    EXPECT_EQ(b.pop(), 2);
    EXPECT_EQ(b.pop(), 1);
    EXPECT_TRUE(b.is_empty());

    EXPECT_EQ(a.pop(), 3);
    EXPECT_EQ(a.pop(), 2);
    EXPECT_EQ(a.pop(), 1);
}

TEST(StackOnListTest, CopyEmpty) {
    Stack_on_List<int> a;
    Stack_on_List<int> b(a);
    EXPECT_TRUE(b.is_empty());
    b.push(1);
    EXPECT_EQ(b.pop(), 1);
    EXPECT_TRUE(a.is_empty());
}

TEST(StackOnListTest, WorksWithStrings) {
    Stack_on_List<std::string> s;
    s.push("alpha");
    s.push("beta");
    EXPECT_EQ(s.top(), "beta");
    EXPECT_EQ(s.pop(), "beta");
    s.push("gamma");
    EXPECT_EQ(s.pop(), "gamma");
    EXPECT_EQ(s.pop(), "alpha");
    EXPECT_TRUE(s.is_empty());
}

TEST(StackOnListTest, CopyWithStrings) {
    Stack_on_List<std::string> a;
    a.push("a");
    a.push("b");
    a.push("c");
    a.pop();
    a.push("d");

    Stack_on_List<std::string> b(a);
    EXPECT_EQ(b.pop(), "d");
    EXPECT_EQ(b.pop(), "b");
    EXPECT_EQ(b.pop(), "a");
    EXPECT_TRUE(b.is_empty());
}

TEST(StackOnListTest, PopEmptyAfterDrain) {
    Stack_on_List<int> s;
    s.push(1);
    s.push(2);
    s.pop();
    s.pop();
    EXPECT_TRUE(s.is_empty());
    EXPECT_THROW(s.pop(), std::logic_error);
}

#endif
