#ifndef LAB2_UI_H
#define LAB2_UI_H

#include <iostream>
#include <string>
#include <limits>
#include <cstdint>

#include "Sequence.h"
#include "MutableArraySequence.h"
#include "ImmutableArraySequence.h"
#include "MutableListSequence.h"
#include "ImmutableListSequence.h"
#include "BitSequence.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include "MapReduceOps.h"
#include "SequenceOperators.h"
#include "Algorithms.h"

// Вспомогательные функции для безопасного ввода
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int inputInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputBuffer();
            return value;
        }
        else {
            std::cout << "Invalid input. Please enter an integer.\n";
            clearInputBuffer();
        }
    }
}

char inputChar(const std::string& prompt) {
    char ch;
    std::cout << prompt;
    std::cin >> ch;
    clearInputBuffer();
    return ch;
}

// Создание целочисленной последовательности с возможностью сразу заполнить её начальными элементами
Sequence<int>* createIntSequence() {
    std::cout << "\nSelect sequence type:\n";
    std::cout << "1. Mutable ArraySequence<int>\n";
    std::cout << "2. Immutable ArraySequence<int>\n";
    std::cout << "3. Mutable ListSequence<int>\n";
    std::cout << "4. Immutable ListSequence<int>\n";
    int choice = inputInt("Your choice: ");
    Sequence<int>* seq = nullptr;
    switch (choice) {
    case 1: seq = new MutableArraySequence<int>(); break;
    case 2: seq = new ImmutableArraySequence<int>(); break;
    case 3: seq = new MutableListSequence<int>(); break;
    case 4: seq = new ImmutableListSequence<int>(); break;
    default:
        std::cout << "Invalid choice. Creating MutableArraySequence by default.\n";
        seq = new MutableArraySequence<int>();
    }

    char ans = inputChar("Do you want to add initial elements? (y/n): ");
    if (ans == 'y' || ans == 'Y') {
        std::cout << "Enter integers (type -999 to stop):\n";
        while (true) {
            int val = inputInt("Value: ");
            if (val == -999) break;
            Sequence<int>* newSeq = seq->Append(val);
            if (newSeq != seq) {  // для immutable
                delete seq;
                seq = newSeq;
            }
        }
    }
    return seq;
}

// Операции над Sequence<int>
void sequenceOperations(Sequence<int>*& seq) {
    bool mutableSeq = dynamic_cast<MutableArraySequence<int>*>(seq) != nullptr ||
        dynamic_cast<MutableListSequence<int>*>(seq) != nullptr;

    while (true) {
        std::cout << "\nCurrent sequence: " << *seq << " (length " << seq->GetLength() << ")\n";
        std::cout << "Operations:\n"
            << "1. Append\n2. Prepend\n3. InsertAt\n4. Get element\n"
            << "5. GetSubsequence\n6. Concat\n7. Map (x*2)\n8. Where (x > 0)\n"
            << "9. Reduce (sum)\n10. Operator[]\n11. Operator+\n12. Operator==\n"
            << "13. Clone\n14. Show length\n0. Back to main menu\n";
        int op = inputInt("Choose operation: ");
        if (op == 0) break;

        try {
            Sequence<int>* newSeq = nullptr;
            int value, index, start, end;
            switch (op) {
            case 1: // Append
                value = inputInt("Enter value: ");
                newSeq = seq->Append(value);
                break;
            case 2: // Prepend
                value = inputInt("Enter value: ");
                newSeq = seq->Prepend(value);
                break;
            case 3: // InsertAt
                value = inputInt("Enter value: ");
                index = inputInt("Enter index: ");
                newSeq = seq->InsertAt(value, index);
                break;
            case 4: // Get
                index = inputInt("Enter index: ");
                std::cout << "Element: " << seq->Get(index) << std::endl;
                break;
            case 5: // GetSubsequence
                start = inputInt("Start index: ");
                end = inputInt("End index: ");
                newSeq = seq->GetSubsequence(start, end);
                break;
            case 6: // Concat с временной последовательностью
            {
                std::cout << "Creating a temporary sequence for concatenation.\n";
                Sequence<int>* temp = seq->CreateEmpty();
                std::cout << "Enter elements (type -999 to stop):\n";
                while (true) {
                    int val = inputInt("Value: ");
                    if (val == -999) break;
                    temp->Append(val);
                }
                newSeq = seq->Concat(*temp);
                delete temp;
            }
            break;
            case 7: // Map
                newSeq = seq->Map([](int x) { return x * 2; });
                std::cout << "Mapped (x*2).\n";
                break;
            case 8: // Where
                newSeq = seq->Where([](int x) { return x > 0; });
                std::cout << "Filtered (x > 0).\n";
                break;
            case 9: // Reduce
            {
                int init = inputInt("Initial value for reduce: ");
                int result = seq->Reduce([](int a, int b) { return a + b; }, init);
                std::cout << "Reduce result: " << result << std::endl;
            }
            break;
            case 10: // operator[]
                index = inputInt("Enter index: ");
                std::cout << "seq[" << index << "] = " << (*seq)[index] << std::endl;
                if (mutableSeq) {
                    char mod = inputChar("Do you want to modify this element? (y/n): ");
                    if (mod == 'y' || mod == 'Y') {
                        value = inputInt("Enter new value: ");
                        auto* mutArr = dynamic_cast<MutableArraySequence<int>*>(seq);
                        if (mutArr) {
                            (*mutArr)[index] = value;
                        }
                        else {
                            auto* mutList = dynamic_cast<MutableListSequence<int>*>(seq);
                            if (mutList) {
                                mutList->Set(index, value);
                            }
                        }
                    }
                }
                break;
            case 11: // operator+
            {
                std::cout << "Creating another sequence for concatenation.\n";
                Sequence<int>* temp = seq->CreateEmpty();
                std::cout << "Enter elements (type -999 to stop):\n";
                while (true) {
                    int val = inputInt("Value: ");
                    if (val == -999) break;
                    temp->Append(val);
                }
                Sequence<int>* sum = *seq + *temp;
                std::cout << "Result: " << *sum << std::endl;
                delete sum;
                delete temp;
            }
            break;
            case 12: // operator==
            {
                std::cout << "Creating another sequence for comparison.\n";
                Sequence<int>* temp = seq->CreateEmpty();
                std::cout << "Enter elements (type -999 to stop):\n";
                while (true) {
                    int val = inputInt("Value: ");
                    if (val == -999) break;
                    temp->Append(val);
                }
                bool eq = (*seq == *temp);
                std::cout << "Sequences are " << (eq ? "equal" : "not equal") << std::endl;
                delete temp;
            }
            break;
            case 13: // Clone
                newSeq = seq->Clone();
                std::cout << "Cloned: " << *newSeq << std::endl;
                break;
            case 14: // Length
                std::cout << "Length: " << seq->GetLength() << std::endl;
                break;
            default:
                std::cout << "Invalid operation.\n";
            }

            if (newSeq != nullptr && newSeq != seq) {
                delete seq;
                seq = newSeq;
                mutableSeq = dynamic_cast<MutableArraySequence<int>*>(seq) != nullptr ||
                    dynamic_cast<MutableListSequence<int>*>(seq) != nullptr;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }
}

// Операции с BitSequence
void bitSequenceOperations() {
    BitSequence* seq = new BitSequence();
    char ans = inputChar("Add initial bits? (y/n): ");
    if (ans == 'y' || ans == 'Y') {
        std::cout << "Enter bits (0/1) and -1 to stop:\n";
        while (true) {
            int val = inputInt("Bit: ");
            if (val == -1) break;
            BitSequence* newSeq = dynamic_cast<BitSequence*>(seq->Append(Bit(val != 0)));
            if (newSeq != seq) {
                delete seq;
                seq = newSeq;
            }
        }
    }

    while (true) {
        std::cout << "\nCurrent BitSequence: " << *seq << " (length " << seq->GetLength() << ")\n";
        std::cout << "Operations:\n"
            << "1. Append bit\n2. Prepend bit\n3. InsertAt bit\n4. Get bit\n"
            << "5. GetSubsequence\n6. Concat\n7. Map (NOT)\n8. Where (bit==1)\n"
            << "9. Reduce (OR)\n10. Operator[]\n11. AND\n12. OR\n13. XOR\n"
            << "14. NOT\n15. Show length\n16. Clone\n0. Back to main menu\n";
        int op = inputInt("Choose operation: ");
        if (op == 0) break;

        try {
            BitSequence* newSeq = nullptr;
            int bitVal, index, start, end;
            switch (op) {
            case 1:
                bitVal = inputInt("Bit (0/1): ");
                newSeq = dynamic_cast<BitSequence*>(seq->Append(Bit(bitVal != 0)));
                break;
            case 2:
                bitVal = inputInt("Bit (0/1): ");
                newSeq = dynamic_cast<BitSequence*>(seq->Prepend(Bit(bitVal != 0)));
                break;
            case 3:
                bitVal = inputInt("Bit (0/1): ");
                index = inputInt("Index: ");
                newSeq = dynamic_cast<BitSequence*>(seq->InsertAt(Bit(bitVal != 0), index));
                break;
            case 4:
                index = inputInt("Index: ");
                std::cout << "Bit: " << seq->Get(index) << std::endl;
                break;
            case 5:
                start = inputInt("Start: ");
                end = inputInt("End: ");
                newSeq = dynamic_cast<BitSequence*>(seq->GetSubsequence(start, end));
                break;
            case 6: {
                BitSequence temp;
                std::cout << "Enter bits for concat (type -1 to stop):\n";
                while (true) {
                    int val = inputInt("Bit: ");
                    if (val == -1) break;
                    temp.Append(Bit(val != 0));
                }
                newSeq = dynamic_cast<BitSequence*>(seq->Concat(temp));
                break;
            }
            case 7:
                newSeq = dynamic_cast<BitSequence*>(seq->Map([](Bit b) { return !b; }));
                std::cout << "Mapped NOT.\n";
                break;
            case 8:
                newSeq = dynamic_cast<BitSequence*>(seq->Where([](Bit b) { return b == Bit(1); }));
                break;
            case 9: {
                int init = inputInt("Initial bit (0/1): ");
                Bit res = seq->Reduce([](Bit a, Bit b) { return a | b; }, Bit(init != 0));
                std::cout << "Reduce (OR) result: " << res << std::endl;
                break;
            }
            case 10:
                index = inputInt("Index: ");
                std::cout << "seq[" << index << "] = " << (*seq)[index] << std::endl;
                break;
            case 11: {
                BitSequence temp;
                std::cout << "Enter bits for AND (type -1 to stop):\n";
                while (true) {
                    int val = inputInt("Bit: ");
                    if (val == -1) break;
                    temp.Append(Bit(val != 0));
                }
                newSeq = seq->AND(temp);
                break;
            }
            case 12: {
                BitSequence temp;
                std::cout << "Enter bits for OR (type -1 to stop):\n";
                while (true) {
                    int val = inputInt("Bit: ");
                    if (val == -1) break;
                    temp.Append(Bit(val != 0));
                }
                newSeq = seq->OR(temp);
                break;
            }
            case 13: {
                BitSequence temp;
                std::cout << "Enter bits for XOR (type -1 to stop):\n";
                while (true) {
                    int val = inputInt("Bit: ");
                    if (val == -1) break;
                    temp.Append(Bit(val != 0));
                }
                newSeq = seq->XOR(temp);
                break;
            }
            case 14:
                newSeq = seq->NOT();
                break;
            case 15:
                std::cout << "Length: " << seq->GetLength() << std::endl;
                break;
            case 16:
                newSeq = dynamic_cast<BitSequence*>(seq->Clone());
                std::cout << "Cloned: " << *newSeq << std::endl;
                break;
            default:
                std::cout << "Invalid operation.\n";
            }

            if (newSeq != nullptr && newSeq != seq) {
                delete seq;
                seq = newSeq;
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }
    delete seq;
}

// Главная функция пользовательского интерфейса
void RunUI() {
    std::cout << "\n=== Interactive Data Structure Demo ===\n";
    while (true) {
        std::cout << "\nMain Menu:\n"
            << "1. Work with Sequence<int> (mutable/immutable array/list)\n"
            << "2. Work with BitSequence\n"
            << "3. Quick test of DynamicArray & LinkedList\n"
            << "0. Exit\n";
        int choice = inputInt("Your choice: ");
        if (choice == 0) break;

        switch (choice) {
        case 1: {
            Sequence<int>* seq = createIntSequence();
            if (seq) {
                sequenceOperations(seq);
                delete seq;
            }
            break;
        }
        case 2:
            bitSequenceOperations();
            break;
        case 3: {
            std::cout << "=== Quick test ===\n";
            int arr[] = { 1, 2, 3 };
            DynamicArray<int> da(arr, 3);
            std::cout << "DynamicArray size = " << da.GetSize() << ", da[0] = " << da[0] << std::endl;
            LinkedList<int> ll(arr, 3);
            std::cout << "LinkedList length = " << ll.GetLength() << ", first = " << ll.GetFirst() << std::endl;
            std::cout << "Test completed.\n";
            break;
        }
        default:
            std::cout << "Invalid choice.\n";
        }
    }
}

#endif