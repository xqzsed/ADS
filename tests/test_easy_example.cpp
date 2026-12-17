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


#include <string>
#include "../lib_queue_on_list/queue_on_list.h"

TEST(QueueOnListConstructor, ZeroCapacityThrows) {
    EXPECT_THROW(TQueueOnList<int>(0), std::invalid_argument);
}

TEST(QueueOnListConstructor, ValidCapacity) {
    TQueueOnList<int> q(5);
    EXPECT_EQ(q.capacity(), 5u);
    EXPECT_EQ(q.size(), 0u);
    EXPECT_TRUE(q.is_empty());
    EXPECT_FALSE(q.is_full());
}

TEST(QueueOnListState, EmptyAfterCreation) {
    TQueueOnList<int> q(3);
    EXPECT_TRUE(q.is_empty());
    EXPECT_FALSE(q.is_full());
    EXPECT_EQ(q.size(), 0u);
}

TEST(QueueOnListState, FullWhenSizeEqualsCapacity) {
    TQueueOnList<int> q(2);
    q.push(1);
    q.push(2);
    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.size(), 2u);
}

TEST(QueueOnListPush, SinglePush) {
    TQueueOnList<int> q(3);
    q.push(42);
    EXPECT_EQ(q.size(), 1u);
    EXPECT_EQ(q.front(), 42);
}

TEST(QueueOnListPush, PushToFullThrows) {
    TQueueOnList<int> q(2);
    q.push(1);
    q.push(2);
    EXPECT_THROW(q.push(3), std::overflow_error);
}

TEST(QueueOnListPop, PopFromEmptyThrows) {
    TQueueOnList<int> q(3);
    EXPECT_THROW(q.pop(), std::underflow_error);
}

TEST(QueueOnListPop, PopReturnsFrontElement) {
    TQueueOnList<int> q(3);
    q.push(10);
    q.push(20);
    EXPECT_EQ(q.pop(), 10);
    EXPECT_EQ(q.pop(), 20);
}

TEST(QueueOnListFront, FrontOnEmptyThrows) {
    TQueueOnList<int> q(3);
    EXPECT_THROW(q.front(), std::underflow_error);
}

TEST(QueueOnListFront, FrontIsModifiable) {
    TQueueOnList<int> q(3);
    q.push(1);
    q.front() = 100;
    EXPECT_EQ(q.pop(), 100);
}

TEST(QueueOnListOrder, FifoOrder) {
    TQueueOnList<int> q(5);
    q.push(1);
    q.push(2);
    q.push(3);
    EXPECT_EQ(q.pop(), 1);
    q.push(4);
    EXPECT_EQ(q.pop(), 2);
    EXPECT_EQ(q.pop(), 3);
    EXPECT_EQ(q.pop(), 4);
}

TEST(QueueOnListCopy, CopyIsIndependent) {
    TQueueOnList<int> q(3);
    q.push(1);
    q.push(2);
    TQueueOnList<int> copy(q);
    copy.pop();
    EXPECT_EQ(q.size(), 2u);
    EXPECT_EQ(copy.size(), 1u);
}

TEST(QueueOnListTypes, StringQueue) {
    TQueueOnList<std::string> q(3);
    q.push("first");
    q.push("second");
    EXPECT_EQ(q.pop(), "first");
    EXPECT_EQ(q.pop(), "second");
}

TEST(QueueOnListCapacityOne, PushPopAlternating) {
    TQueueOnList<int> q(1);
    q.push(1);
    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.pop(), 1);
    EXPECT_TRUE(q.is_empty());
}


#include "../lib_singly_linked_list/singly_linked_list.h"

TEST(ClassSinglyLinkedList, can_create_with_default_constructor) {
    SingleList<int> l;

    EXPECT_TRUE(l.is_empty());
    EXPECT_EQ(l.size(), 0);
    EXPECT_EQ(l.head(), nullptr);
    EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_create_with_initializer_list) {
    SingleList<int> l = { 1, 2, 3 };

    EXPECT_FALSE(l.is_empty());
    EXPECT_EQ(l.size(), 3);
    EXPECT_NE(l.head(), nullptr);
    EXPECT_NE(l.tail(), nullptr);
    EXPECT_EQ(l.head()->data, 1);
    EXPECT_EQ(l.tail()->data, 3);
}

TEST(ClassSinglyLinkedList, can_create_with_copy_constructor) {
    SingleList<int> l1 = { 1, 2, 3 };
    SingleList<int> l2(l1);

    EXPECT_EQ(l1, l2);

    l1.pop_front();

    EXPECT_EQ(l1.size(), 2);
    EXPECT_EQ(l2.size(), 3);
}

TEST(ClassSinglyLinkedList, can_default_assign) {
    SingleList<int> l1 = { 1, 2, 3 };
    SingleList<int> l2;
    l2 = l1;

    EXPECT_EQ(l1, l2);

    l1.pop_front();

    EXPECT_EQ(l1.size(), 2);
    EXPECT_EQ(l2.size(), 3);
}

TEST(ClassSinglyLinkedList, can_create_with_move_constructor) {
    SingleList<int> l1 = { 1, 2, 3 };
    SingleList<int> l2(std::move(l1));

    EXPECT_EQ(l2.size(), 3);
    EXPECT_TRUE(l1.is_empty());
    EXPECT_EQ(l1.head(), nullptr);
    EXPECT_EQ(l1.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_move_assign) {
    SingleList<int> l1 = { 1, 2, 3 };
    SingleList<int> l2;
    l2 = std::move(l1);

    EXPECT_EQ(l2.size(), 3);
    EXPECT_TRUE(l1.is_empty());
    EXPECT_EQ(l1.head(), nullptr);
    EXPECT_EQ(l1.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_push_front) {
    SingleList<int> l;
    l.push_front(10);

    EXPECT_EQ(l.head()->data, 10);
    EXPECT_EQ(l.tail()->data, 10);
    EXPECT_EQ(l.size(), 1);

    l.push_front(20);

    EXPECT_EQ(l.head()->data, 20);
    EXPECT_EQ(l.tail()->data, 10);
    EXPECT_EQ(l.size(), 2);
}

TEST(ClassSinglyLinkedList, can_push_back) {
    SingleList<int> l;
    l.push_back(10);
    EXPECT_EQ(l.head()->data, 10);
    EXPECT_EQ(l.tail()->data, 10);
    EXPECT_EQ(l.size(), 1);

    l.push_back(20);
    EXPECT_EQ(l.head()->data, 10);
    EXPECT_EQ(l.tail()->data, 20);
    EXPECT_EQ(l.size(), 2);
}

TEST(ClassSinglyLinkedList, can_insert_by_index) {
    SingleList<int> l = { 1, 3 };
    TNode<int>* inserted = l.insert(2, 1);

    EXPECT_NE(inserted, nullptr);
    EXPECT_EQ(inserted->data, 2);
    EXPECT_EQ(l.size(), 3);

    l.insert(0, static_cast<size_t>(0));
    // comp can think that 0 is nullptr

    EXPECT_EQ(l.head()->data, 0);

    l.insert(4, l.size());

    EXPECT_EQ(l.tail()->data, 4);

    SingleList<int> expected = { 0, 1, 2, 3, 4 };
    EXPECT_EQ(l, expected);
}

TEST(ClassSinglyLinkedList, can_throw_when_insert_by_index_out_of_range) {
    SingleList<int> l = { 1, 2 };
    EXPECT_THROW(l.insert(10, 5), std::out_of_range);
}

TEST(ClassSinglyLinkedList, can_throw_when_insert_by_wrong_node) {
    SingleList<int> l = { 10, 20 };
    TNode<int> foreign_node(100);

    EXPECT_THROW(l.insert(50, &foreign_node), std::logic_error);
    EXPECT_THROW(l.insert(50, nullptr), std::logic_error);
}

TEST(ClassSinglyLinkedList, can_pop_front) {
    SingleList<int> l = { 1, 2, 3 };

    EXPECT_EQ(l.pop_front(), 1);
    EXPECT_EQ(l.head()->data, 2);
    EXPECT_EQ(l.size(), 2U);

    EXPECT_EQ(l.pop_front(), 2);
    EXPECT_EQ(l.pop_front(), 3);
    EXPECT_TRUE(l.is_empty());
    EXPECT_EQ(l.head(), nullptr);
    EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_pop_back) {
    SingleList<int> l = { 1, 2, 3 };

    EXPECT_EQ(l.pop_back(), 3);
    EXPECT_EQ(l.tail()->data, 2);
    EXPECT_EQ(l.size(), 2U);

    EXPECT_EQ(l.pop_back(), 2);
    EXPECT_EQ(l.pop_back(), 1);
    EXPECT_TRUE(l.is_empty());
    EXPECT_EQ(l.head(), nullptr);
    EXPECT_EQ(l.tail(), nullptr);
}

TEST(ClassSinglyLinkedList, can_throw_when_pop_in_empty) {
    SingleList<int> l;

    EXPECT_THROW(l.pop_front(), std::underflow_error);
    EXPECT_THROW(l.pop_back(), std::underflow_error);
}

TEST(ClassSinglyLinkedList, can_erase_by_index) {
    SingleList<int> l = { 10, 20, 30, 40 };

    EXPECT_EQ(l.erase(1), 20);
    EXPECT_EQ(l.size(), 3U);

    EXPECT_EQ(l.erase(0), 10);
    EXPECT_EQ(l.erase(l.size() - 1), 40);

    EXPECT_EQ(l.head()->data, 30);
    EXPECT_EQ(l.tail()->data, 30);
    EXPECT_EQ(l.size(), 1U);
}

TEST(ClassSinglyLinkedList, can_throw_when_erase_out_of_range) {
    SingleList<int> l = { 1, 2 };

    EXPECT_THROW(l.erase(2), std::out_of_range);
}

TEST(ClassSinglyLinkedList, can_compare_lists) {
    SingleList<int> l1 = { 1, 2, 3 };
    SingleList<int> l2 = { 1, 2, 4 };
    SingleList<int> l3 = { 1, 2, 3 };

    EXPECT_TRUE(l1 != l2);
    EXPECT_FALSE(l1 != l1);
    EXPECT_TRUE(l1 == l3);
}

TEST(ClassIteratorForSLL, can_use_begin_and_end) {
    SingleList<int> l = { 10, 20, 30 };
    SingleList<int>::iterator it = l.begin();

    EXPECT_EQ(*it, 10);
    EXPECT_TRUE(it != l.end());
}

TEST(ClassIteratorForSLL, can_modify_elements_via_iterator) {
    SingleList<int> l = { 1, 2, 3 };
    SingleList<int>::iterator it = l.begin();
    *it = 10;

    EXPECT_EQ(l.head()->data, 10);
}

TEST(ClassIteratorForSLL, can_use_prefix_increment) {
    SingleList<int> l = { 10, 20, 30 };
    SingleList<int>::iterator it = l.begin();
    SingleList<int>::iterator ref = ++it;

    EXPECT_EQ(*it, 20);
    EXPECT_EQ(*ref, 20);
}

TEST(ClassIteratorForSLL, can_use_postfix_increment) {
    SingleList<int> l = { 10, 20, 30 };
    SingleList<int>::iterator it = l.begin();
    SingleList<int>::iterator old = it++;

    EXPECT_EQ(*old, 10);
    EXPECT_EQ(*it, 20);
}

TEST(ClassIteratorForSLL, can_use_addition_assignment_offset) {
    SingleList<int> l = { 10, 20, 30, 40 };
    SingleList<int>::iterator it = l.begin();
    it += 2;

    EXPECT_EQ(*it, 30);
}

TEST(ClassIteratorForSLL, can_use_addition_operator_offset) {
    SingleList<int> l = { 10, 20, 30, 40 };
    SingleList<int>::iterator offset_it = l.begin() + 3;

    EXPECT_EQ(*offset_it, 40);
}

TEST(ClassIteratorForSLL, can_use_addition_assignment_operator_offset_out) {
    SingleList<int> l = { 10, 20, 30, 40 };
    SingleList<int>::iterator offset_it = l.begin() + 10;
    SingleList<int>::iterator out_it;

    EXPECT_EQ(offset_it, out_it);
}

TEST(ClassIteratorForSLL, can_compare_iterators) {
    SingleList<int> l = { 10, 20 };
    SingleList<int>::iterator it1 = l.begin();
    SingleList<int>::iterator it2 = l.begin();

    EXPECT_TRUE(it1 == it2);

    ++it2;

    EXPECT_TRUE(it1 != it2);
}

TEST(ClassIteratorForSLL, can_work_with_range_based_for) {
    SingleList<int> l = { 1, 2, 3 };
    int sum = 0;
    for (int val : l) {
        sum += val;
    }

    EXPECT_EQ(sum, 6);
}

TEST(ClassIteratorForSLL, can_use_const_iterator) {
    const SingleList<int> l = { 100, 200 };
    SingleList<int>::const_iterator it = l.cbegin();

    EXPECT_EQ(*it, 100);
    EXPECT_TRUE(it != l.cend());
}