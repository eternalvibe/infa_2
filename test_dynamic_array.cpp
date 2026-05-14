#include "DynamicArray.h"
#include "test_utils.h"
#include <iostream>

void TestDynamicArray() {
    int items[] = { 1, 2, 3 };
    DynamicArray<int> arr(items, 3);
    assert(arr.GetSize() == 3);
    assert(arr.Get(0) == 1);
    arr.Set(1, 10);
    assert(arr.Get(1) == 10);

    arr.Resize(5);
    assert(arr.GetSize() == 5);
    assert(arr.Get(3) == 0);
    arr.Resize(2);
    assert(arr.GetSize() == 2);
    ASSERT_THROW(arr.Get(2), std::out_of_range);

    DynamicArray<int> empty(0);
    assert(empty.GetSize() == 0);
    ASSERT_THROW(empty.Get(0), std::out_of_range);

    DynamicArray<int> original(2);
    original.Set(0, 100);
    DynamicArray<int> copyConstructed(original);
    assert(copyConstructed.Get(0) == 100);
    copyConstructed.Set(0, 200);
    assert(original.Get(0) == 100);

    DynamicArray<int> copyAssigned = original;
    copyAssigned.Set(0, 300);
    assert(original.Get(0) == 100);

    DynamicArray<int> moved(std::move(original));
    assert(moved.GetSize() == 2);
    assert(original.GetSize() == 0);

    DynamicArray<int> idxArr(3);
    idxArr[0] = 42;
    assert(idxArr[0] == 42);
    const DynamicArray<int>& cref = idxArr;
    assert(cref[0] == 42);
    ASSERT_THROW(idxArr[3], std::out_of_range);

    std::cout << "DynamicArray tests passed.\n";
}