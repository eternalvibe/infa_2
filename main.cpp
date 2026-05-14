#include "UI.h"
#include <iostream>

// ќбъ€влени€ всех тестовых функций (можно вынести в test_utils.h)
void TestDynamicArray();
void TestLinkedList();
void TestArraySequence();
void TestListSequence();
void TestBitSequence();
void TestMapReduceOps();
void TestAlgorithms();

int main() {
    TestDynamicArray();
    TestLinkedList();
    TestArraySequence();
    TestListSequence();
    TestBitSequence();
    TestMapReduceOps();
    TestAlgorithms();
    std::cout << "All extended tests passed successfully.\n";

    RunUI();
    return 0;
}