#include "LinkedList.h"
#include "test_utils.h"
#include <iostream>

void TestLinkedList() {
    LinkedList<int> empty;
    assert(empty.GetLength() == 0);
    ASSERT_THROW(empty.GetFirst(), std::out_of_range);
    ASSERT_THROW(empty.GetLast(), std::out_of_range);
    ASSERT_THROW(empty.Get(0), std::out_of_range);
    ASSERT_THROW(empty.Set(0, 42), std::out_of_range);

    int arr[] = { 10, 20, 30 };
    LinkedList<int> list(arr, 3);
    assert(list.GetFirst() == 10);
    assert(list.GetLast() == 30);
    assert(list.Get(1) == 20);

    list.Append(40);
    assert(list.GetLast() == 40);
    list.Prepend(5);
    assert(list.GetFirst() == 5);

    list.InsertAt(99, 1);
    assert(list.Get(1) == 99);
    list.InsertAt(100, list.GetLength());
    assert(list.GetLast() == 100);
    ASSERT_THROW(list.InsertAt(0, list.GetLength() + 1), std::out_of_range);

    list.Set(2, 777);
    assert(list.Get(2) == 777);

    LinkedList<int>* sub = list.GetSubList(1, 3);
    assert(sub->GetLength() == 2);
    assert(sub->Get(0) == 99);
    ASSERT_THROW(list.GetSubList(2, 10), std::out_of_range);
    ASSERT_THROW(list.GetSubList(5, 3), std::out_of_range);
    delete sub;

    LinkedList<int> other(arr, 2);
    LinkedList<int>* concat = list.Concat(other);
    assert(concat->GetLength() == list.GetLength() + other.GetLength());
    assert(list.GetLength() == 7);
    delete concat;

    LinkedList<int> copy(list);
    assert(copy.GetLength() == list.GetLength());
    copy.Set(0, 111);
    assert(list.GetFirst() != 111);

    std::cout << "LinkedList tests passed.\n";
}