// Copyright 2026 xqzsed

#include <gtest/gtest.h>
#include "../lib_easy_example/easy_example.h"

#define EPSILON 0.000001

TEST(TestEasyExampleLib, can_div) {
  // Arrange
  int x = 10;
  int y = 2;

  // Act & Assert
  ASSERT_NO_THROW(division(x, y));
}

TEST(TestEasyExampleLib, can_div_correctly) {
    // Arrange
    int x = 6;
    int y = 2;

    // Act
    int actual_result = division(x, y);

    // Assert
    int expected_result = 3;
    EXPECT_EQ(expected_result, actual_result);
}

TEST(TestEasyExampleLib, can_div_correctly_with_remainder) {
    // Arrange
    int x = 5;
    int y = 4;

    // Act
    float actual_result = division(x, y);

    // Assert
    float expected_result = 1.25;
    EXPECT_NEAR(expected_result, actual_result, EPSILON);
}

TEST(TestEasyExampleLib, throw_when_try_div_by_zero) {
  // Arrange
  int x = 10;
  int y = 0;

  // Act & Assert
  ASSERT_ANY_THROW(division(x, y));
}


#include "../lib_stack_on_mass/stack.h"

TEST(TestAlgoritmCheckBreackers, CorrectBreakets) {
    std::string test = "{()}";
    EXPECT_TRUE(check_breckets(test));
}
TEST(TestCheckBrackets, DifficultCorrectBrackets) {
    std::string test = "{(())()[()()]}";
    EXPECT_TRUE(check_breckets(test));
}
TEST(TestCheckBrackets, EasyInorrectBrackets) {
    std::string test = "{(([]}";
    EXPECT_FALSE(check_breckets(test));
}
TEST(TestCheckBrackets, DifficultInorrectBrackets) {
    std::string test = "{(())()[(){()]}";
    EXPECT_FALSE(check_breckets(test));
}
TEST(TStackOnMassTest, CanCreateStackWithPositiveLength) {
    ASSERT_NO_THROW(TStackOnMass<int> s(5));
    TStackOnMass<int> s(5);
    EXPECT_TRUE(s.is_empty());
    EXPECT_FALSE(s.is_full());
}
TEST(TStackOnMassTest, ZeroSizeStackIsBothEmptyAndFull) {
    TStackOnMass<int> s(0);
    EXPECT_TRUE(s.is_empty());
    EXPECT_TRUE(s.is_full());
    EXPECT_THROW(s.push(1), std::out_of_range);
    EXPECT_THROW(s.pop(), std::out_of_range);
    EXPECT_THROW(s.top(), std::out_of_range);
}
TEST(TStackOnMassTest, PushTopPopWorkCorrectlyLIFO) {
    TStackOnMass<int> s(3);

    s.push(10);
    EXPECT_FALSE(s.is_empty());
    EXPECT_FALSE(s.is_full());
    EXPECT_EQ(s.top(), 10);

    s.push(20);
    EXPECT_EQ(s.top(), 20);

    s.push(30);
    EXPECT_TRUE(s.is_full());
    EXPECT_EQ(s.top(), 30);

    EXPECT_EQ(s.pop(), 30);
    EXPECT_FALSE(s.is_full());
    EXPECT_EQ(s.top(), 20);

    EXPECT_EQ(s.pop(), 20);
    EXPECT_EQ(s.pop(), 10);
    EXPECT_TRUE(s.is_empty());
}
TEST(TStackOnMassTest, CanModifyTopElementByReference) {
    TStackOnMass<int> s(2);
    s.push(5);
    s.top() = 42;
    EXPECT_EQ(s.top(), 42);
    EXPECT_EQ(s.pop(), 42);
}
TEST(TStackOnMassTest, ThrowsOnOverflowAndUnderflow) {
    TStackOnMass<int> s(2);
    EXPECT_THROW(s.pop(), std::out_of_range);
    EXPECT_THROW(s.top(), std::out_of_range);
    // Предел
    s.push(1);
    s.push(2);
    EXPECT_THROW(s.push(3), std::out_of_range);
}
TEST(TStackOnMassTest, CopyConstructorCreatesIndependentDeepCopy) {
    TStackOnMass<int> s1(3);
    s1.push(100);
    s1.push(200);

    TStackOnMass<int> s2(s1);
    EXPECT_FALSE(s2.is_empty());
    EXPECT_EQ(s2.top(), 200);

    s2.pop();
    s2.push(999);

    EXPECT_EQ(s1.top(), 200);
    EXPECT_EQ(s2.top(), 999);
}
TEST(TStackOnMassTest, CanCopyEmptyStack) {
    TStackOnMass<int> s1(5);
    ASSERT_NO_THROW(TStackOnMass<int> s2(s1));

    TStackOnMass<int> s2(s1);
    EXPECT_TRUE(s2.is_empty());
    EXPECT_FALSE(s2.is_full());
}
TEST(TStackOnMassTest, WorksWithNonTrivialTypes) {
    TStackOnMass<std::string> s(2);
    s.push("first");
    s.push("second");

    EXPECT_EQ(s.top(), "second");
    EXPECT_EQ(s.pop(), "second");
    EXPECT_EQ(s.pop(), "first");
    EXPECT_TRUE(s.is_empty());
}


#include "../lib_queue_on_mass/queue.h"

TEST(ClassQueueOnMass, can_create_with_size_cons) {
    TQueueOnMass<int> q(5);

    EXPECT_TRUE(q.is_empty());
    EXPECT_FALSE(q.is_full());
    EXPECT_EQ(q.size(), 5);
}

TEST(ClassQueueOnMass, can_throw_when_creating_with_zero_size) {
    ASSERT_THROW(TQueueOnMass<int> q(0), std::invalid_argument);
}

TEST(ClassQueueOnMass, can_create_with_copy_cons) {
    TQueueOnMass<int> q1(3);
    q1.push(10);
    q1.push(20);
    TQueueOnMass<int> q2(q1);

    EXPECT_EQ(q2.size(), 3);
    EXPECT_FALSE(q2.is_empty());
    EXPECT_FALSE(q2.is_full());
    EXPECT_EQ(q2.pop(), 10);
    EXPECT_EQ(q2.pop(), 20);
    EXPECT_TRUE(q2.is_empty());

    EXPECT_FALSE(q1.is_empty());

    EXPECT_EQ(q1.size(), 3);
    EXPECT_EQ(q1.pop(), 10);
    EXPECT_EQ(q1.pop(), 20);
    EXPECT_TRUE(q1.is_empty());
}

TEST(ClassQueueOnMass, can_get_front) {
    TQueueOnMass<int> q(3);
    q.push(42);

    EXPECT_EQ(q.front(), 42);
    EXPECT_EQ(q.size(), 3);
    EXPECT_FALSE(q.is_empty());
    EXPECT_FALSE(q.is_full());
}

TEST(ClassQueueOnMass, can_set_front) {
    TQueueOnMass<int> q(3);
    q.push(42);

    q.front() = 52;

    EXPECT_EQ(q.front(), 52);
    EXPECT_EQ(q.size(), 3);
    EXPECT_FALSE(q.is_empty());
    EXPECT_FALSE(q.is_full());
    EXPECT_EQ(q.pop(), 52);
    EXPECT_TRUE(q.is_empty());
}

TEST(ClassQueueOnMass, can_throw_when_get_front_in_empty) {
    TQueueOnMass<int> q(3);

    ASSERT_THROW(q.front(), std::underflow_error);
}

TEST(ClassQueueOnMass, can_push) {
    TQueueOnMass<int> q(2);

    EXPECT_TRUE(q.is_empty());

    q.push(1);

    EXPECT_EQ(q.size(), 2);
    EXPECT_FALSE(q.is_empty());
    EXPECT_FALSE(q.is_full());
    EXPECT_EQ(q.front(), 1);

    q.push(2);

    EXPECT_EQ(q.size(), 2);
    EXPECT_FALSE(q.is_empty());
    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.front(), 1);
}

TEST(ClassQueueOnMass, can_throw_when_push_in_full) {
    TQueueOnMass<int> q(2);
    q.push(1);
    q.push(2);

    ASSERT_THROW(q.push(3), std::overflow_error);

    EXPECT_EQ(q.size(), 2);
    EXPECT_FALSE(q.is_empty());
    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.pop(), 1);
    EXPECT_EQ(q.pop(), 2);
}

TEST(ClassQueueOnMass, can_pop) {
    TQueueOnMass<int> q(3);
    q.push(100);
    q.push(200);

    EXPECT_EQ(q.size(), 3);
    EXPECT_FALSE(q.is_empty());
    EXPECT_FALSE(q.is_full());
    EXPECT_EQ(q.pop(), 100);
    EXPECT_EQ(q.front(), 200);

    EXPECT_EQ(q.pop(), 200);
    EXPECT_EQ(q.size(), 3);
    EXPECT_TRUE(q.is_empty());
    EXPECT_FALSE(q.is_full());
}

TEST(ClassQueueOnMass, can_throw_when_pop_in_empty) {
    TQueueOnMass<int> q(3);

    ASSERT_THROW(q.pop(), std::underflow_error);
}

TEST(ClassQueueOnMass, can_combinate_push_and_pop) {
    TQueueOnMass<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);

    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.front(), 1);
    EXPECT_EQ(q.pop(), 1);
    EXPECT_FALSE(q.is_full());
    EXPECT_EQ(q.front(), 2);

    q.push(4);
    EXPECT_TRUE(q.is_full());

    EXPECT_EQ(q.pop(), 2);
    EXPECT_EQ(q.pop(), 3);
    EXPECT_EQ(q.pop(), 4);
    EXPECT_TRUE(q.is_empty());

    q.push(5);
    EXPECT_EQ(q.front(), 5);
    EXPECT_EQ(q.pop(), 5);
    EXPECT_TRUE(q.is_empty());
}


#include "../lib_stack_on_list/stack_on_list.h"

TEST(ClassStackOnList, can_create_with_size_cons) {
    TStackOnList<int> s(5);

    EXPECT_TRUE(s.is_empty());
    EXPECT_FALSE(s.is_full());
    EXPECT_EQ(s.capacity(), 5);
}

TEST(ClassStackOnList, can_throw_when_creating_with_zero_size) {
    ASSERT_THROW(TStackOnList<int> s(0), std::invalid_argument);
}

TEST(ClassStackOnList, can_create_with_copy_cons) {
    TStackOnList<int> s1(3);
    s1.push(10);
    s1.push(20);
    TStackOnList<int> s2(s1);

    EXPECT_EQ(s2.capacity(), 3);
    EXPECT_FALSE(s2.is_empty());
    EXPECT_FALSE(s2.is_full());
    EXPECT_EQ(s2.pop(), 20);
    EXPECT_EQ(s2.pop(), 10);
    EXPECT_TRUE(s2.is_empty());

    EXPECT_FALSE(s1.is_empty());

    EXPECT_EQ(s1.capacity(), 3);
    EXPECT_EQ(s1.pop(), 20);
    EXPECT_EQ(s1.pop(), 10);
    EXPECT_TRUE(s1.is_empty());
}

TEST(ClassStackOnList, can_get_top) {
    TStackOnList<int> s(3);
    s.push(42);

    EXPECT_EQ(s.top(), 42);
    EXPECT_EQ(s.capacity(), 3);
    EXPECT_FALSE(s.is_empty());
    EXPECT_FALSE(s.is_full());
}

TEST(ClassStackOnList, can_set_top) {
    TStackOnList<int> s(3);
    s.push(42);

    s.top() = 52;

    EXPECT_EQ(s.top(), 52);
    EXPECT_EQ(s.capacity(), 3);
    EXPECT_FALSE(s.is_empty());
    EXPECT_FALSE(s.is_full());
    EXPECT_EQ(s.pop(), 52);
    EXPECT_TRUE(s.is_empty());
}

TEST(ClassStackOnList, can_throw_when_get_top_in_empty) {
    TStackOnList<int> s(3);

    ASSERT_THROW(s.top(), std::underflow_error);
}

TEST(ClassStackOnList, can_push) {
    TStackOnList<int> s(2);

    EXPECT_TRUE(s.is_empty());

    s.push(1);

    EXPECT_EQ(s.capacity(), 2);
    EXPECT_FALSE(s.is_empty());
    EXPECT_FALSE(s.is_full());
    EXPECT_EQ(s.top(), 1);

    s.push(2);

    EXPECT_EQ(s.capacity(), 2);
    EXPECT_FALSE(s.is_empty());
    EXPECT_TRUE(s.is_full());
    EXPECT_EQ(s.top(), 2);
}

TEST(ClassStackOnList, can_throw_when_push_in_full) {
    TStackOnList<int> s(2);
    s.push(1);
    s.push(2);

    ASSERT_THROW(s.push(3), std::overflow_error);

    EXPECT_EQ(s.capacity(), 2);
    EXPECT_FALSE(s.is_empty());
    EXPECT_TRUE(s.is_full());
    EXPECT_EQ(s.pop(), 2);
    EXPECT_EQ(s.pop(), 1);
}

TEST(ClassStackOnList, can_pop) {
    TStackOnList<int> s(3);
    s.push(100);
    s.push(200);

    EXPECT_EQ(s.capacity(), 3);
    EXPECT_FALSE(s.is_empty());
    EXPECT_FALSE(s.is_full());
    EXPECT_EQ(s.pop(), 200);
    EXPECT_EQ(s.top(), 100);

    EXPECT_EQ(s.pop(), 100);
    EXPECT_EQ(s.capacity(), 3);
    EXPECT_TRUE(s.is_empty());
    EXPECT_FALSE(s.is_full());
}

TEST(ClassStackOnList, can_throw_when_pop_in_empty) {
    TStackOnList<int> s(3);

    ASSERT_THROW(s.pop(), std::underflow_error);
}

TEST(ClassStackOnList, can_combinate_push_and_pop) {
    TStackOnList<int> s(3);
    s.push(1);
    s.push(2);
    s.push(3);

    EXPECT_TRUE(s.is_full());
    EXPECT_EQ(s.top(), 3);
    EXPECT_EQ(s.pop(), 3);
    EXPECT_FALSE(s.is_full());
    EXPECT_EQ(s.top(), 2);

    s.push(4);
    EXPECT_TRUE(s.is_full());

    EXPECT_EQ(s.pop(), 4);
    EXPECT_EQ(s.pop(), 2);
    EXPECT_EQ(s.pop(), 1);
    EXPECT_TRUE(s.is_empty());

    s.push(5);
    EXPECT_EQ(s.top(), 5);
    EXPECT_EQ(s.pop(), 5);
    EXPECT_TRUE(s.is_empty());
}

TEST(ClassStackOnList, can_get_size_in_empty) {
    TStackOnList<int> s(3);

    EXPECT_EQ(s.size(), 0);
}

TEST(ClassStackOnList, can_get_size_in_non_empty) {
    TStackOnList<int> s(3);
    s.push(99);

    EXPECT_EQ(s.size(), 1);
}