#include <gtest/gtest.h>
#include <vector>
#include "singly_linked_list.h"

// Вспомогательная функция для проверки содержимого списка
template<typename T>
std::vector<T> to_vector(List<T>& list) {
    std::vector<T> result;
    for (auto it = list.begin(); it != list.end(); ++it) {
        result.push_back(*it);
    }
    return result;
}

TEST(ListTest, DefaultConstructor) {
    List<int> list;
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(ListTest, CountConstructor) {
    List<int> list(3);
    EXPECT_EQ(to_vector(list), (std::vector<int>{0, 0, 0}));
}

TEST(ListTest, CountConstructorZero) {
    List<int> list(0);
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(ListTest, CopyConstructor) {
    List<int> a;
    a.insert_front(1);
    a.insert_front(2);
    List<int> b(a);
    EXPECT_EQ(to_vector(b), (std::vector<int>{2, 1}));
    // независимость: меняем b, a не меняется
    b.insert_front(3);
    EXPECT_EQ(to_vector(a), (std::vector<int>{2, 1}));
    EXPECT_EQ(to_vector(b), (std::vector<int>{3, 2, 1}));
}

TEST(ListTest, MoveConstructor) {
    List<int> a;
    a.insert_front(1);
    a.insert_front(2);
    List<int> b(std::move(a));
    EXPECT_EQ(to_vector(b), (std::vector<int>{2, 1}));
    EXPECT_TRUE(a.begin() == a.end());
}

TEST(ListTest, CopyAssignment) {
    List<int> a;
    a.insert_front(1);
    a.insert_front(2);
    List<int> b;
    b.insert_front(99);
    b = a;
    EXPECT_EQ(to_vector(b), (std::vector<int>{2, 1}));
}

TEST(ListTest, CopyAssignmentLongerToShorter) {
    List<int> a;
    a.insert_front(1); a.insert_front(2); a.insert_front(3); // [3,2,1]
    List<int> b;
    b.insert_front(10);                                     // [10]
    a = b;
    EXPECT_EQ(to_vector(a), (std::vector<int>{10}));
}

TEST(ListTest, CopyAssignmentShorterToLonger) {
    List<int> a;
    a.insert_front(1);                                      // [1]
    List<int> b;
    b.insert_front(10); b.insert_front(20); b.insert_front(30); // [30,20,10]
    a = b;
    EXPECT_EQ(to_vector(a), (std::vector<int>{30, 20, 10}));
}

TEST(ListTest, CopyAssignmentToEmpty) {
    List<int> a;
    a.insert_front(1); a.insert_front(2);
    List<int> b;
    a = b;
    EXPECT_TRUE(a.begin() == a.end());
}

TEST(ListTest, CopyAssignmentFromEmpty) {
    List<int> a;
    List<int> b;
    b.insert_front(1); b.insert_front(2);
    a = b;
    EXPECT_EQ(to_vector(a), (std::vector<int>{2, 1}));
}

TEST(ListTest, SelfAssignment) {
    List<int> a;
    a.insert_front(1); a.insert_front(2);
    a = a;
    EXPECT_EQ(to_vector(a), (std::vector<int>{2, 1}));
}

TEST(ListTest, MoveAssignment) {
    List<int> a;
    a.insert_front(1);
    List<int> b;
    b.insert_front(2); b.insert_front(3);
    a = std::move(b);
    EXPECT_EQ(to_vector(a), (std::vector<int>{3, 2}));
    EXPECT_TRUE(b.begin() == b.end());
}

TEST(ListTest, SelfMoveAssignment) {
    List<int> a;
    a.insert_front(1);
    a = std::move(a);
    // не должно падать; содержимое может остаться, но не UB
    EXPECT_NO_FATAL_FAILURE((void)a.begin());
}

TEST(ListTest, InsertFront) {
    List<int> list;
    auto it = list.insert_front(1);
    EXPECT_EQ(*it, 1);
    it = list.insert_front(2);
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(to_vector(list), (std::vector<int>{2, 1}));
}

TEST(ListTest, EraseFront) {
    List<int> list;
    list.insert_front(1);
    list.insert_front(2);
    auto it = list.erase_front();
    EXPECT_EQ(*it, 1);
    EXPECT_EQ(to_vector(list), (std::vector<int>{1}));
    it = list.erase_front();
    EXPECT_TRUE(it == list.end());
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(ListTest, EraseFrontOnEmpty) {
    List<int> list;
    auto it = list.erase_front();
    EXPECT_TRUE(it == list.end());
}

TEST(ListTest, InsertAfter) {
    List<int> list;
    auto it = list.insert_front(1); // [1], it -> 1
    list.insert_after(it, 2);       // [1, 2]
    EXPECT_EQ(to_vector(list), (std::vector<int>{1, 2}));

    // вставка после конца не меняет список
    auto res = list.insert_after(list.end(), 99);
    EXPECT_TRUE(res == list.end());
    EXPECT_EQ(to_vector(list), (std::vector<int>{1, 2}));
}

TEST(ListTest, InsertAfterMiddle) {
    List<int> list;
    list.insert_front(1);
    list.insert_front(2);
    list.insert_front(3);           // [3,2,1]
    auto it = list.begin();         // -> 3
    list.insert_after(it, 99);      // [3,99,2,1]
    EXPECT_EQ(to_vector(list), (std::vector<int>{3, 99, 2, 1}));
}

TEST(ListTest, EraseAfter) {
    List<int> list;
    list.insert_front(1);
    list.insert_front(2);
    list.insert_front(3);           // [3,2,1]
    auto it = list.begin();         // -> 3
    auto next = list.erase_after(it); // удаляем 2, next -> 1
    EXPECT_EQ(*next, 1);
    EXPECT_EQ(to_vector(list), (std::vector<int>{3, 1}));
}

TEST(ListTest, EraseAfterLast) {
    List<int> list;
    list.insert_front(1);
    auto it = list.begin();         // -> 1
    auto res = list.erase_after(it); // после 1 ничего нет
    EXPECT_TRUE(res == list.end());
    EXPECT_EQ(to_vector(list), (std::vector<int>{1}));
}

TEST(ListTest, EraseAfterEnd) {
    List<int> list;
    list.insert_front(1);
    auto res = list.erase_after(list.end());
    EXPECT_TRUE(res == list.end());
    EXPECT_EQ(to_vector(list), (std::vector<int>{1}));
}

TEST(ListTest, IteratorPostIncrement) {
    List<int> list;
    list.insert_front(1);
    list.insert_front(2);           // [2,1]
    auto it = list.begin();
    auto old = it++;
    EXPECT_EQ(*old, 2);
    EXPECT_EQ(*it, 1);
}

TEST(ListTest, IteratorEquality) {
    List<int> list;
    list.insert_front(1);
    auto it1 = list.begin();
    auto it2 = list.begin();
    EXPECT_TRUE(it1 == it2);
    ++it1;
    EXPECT_TRUE(it1 != it2);
    EXPECT_TRUE(it1 == list.end());
}

TEST(ListTest, EmptyListBeginEnd) {
    List<int> list;
    EXPECT_TRUE(list.begin() == list.end());
}

TEST(ListTest, RangeBasedFor) {
    List<int> list;
    list.insert_front(1);
    list.insert_front(2);
    list.insert_front(3);
    std::vector<int> got;
    for (int x : list) got.push_back(x);
    EXPECT_EQ(got, (std::vector<int>{3, 2, 1}));
}

TEST(ListTest, ModifyThroughIterator) {
    List<int> list;
    list.insert_front(1);
    auto it = list.begin();
    *it = 42;
    EXPECT_EQ(*list.begin(), 42);
}