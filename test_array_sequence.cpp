#include "MutableArraySequence.h"
#include "ImmutableArraySequence.h"
#include "test_utils.h"
#include <iostream>

template<typename SeqType>
void TestArraySequenceCommon(SeqType& seq, const char* name, bool isMutable) {
    SeqType empty;
    assert(empty.GetLength() == 0);
    ASSERT_THROW(empty.GetFirst(), std::out_of_range);
    ASSERT_THROW(empty.GetLast(), std::out_of_range);
    ASSERT_THROW(empty.Get(0), std::out_of_range);

    int initLen = seq.GetLength();
    auto* afterAppend = seq.Append(100);
    if (isMutable) {
        assert(seq.GetLength() == initLen + 1);
        assert(seq.GetLast() == 100);
    }
    else {
        assert(seq.GetLength() == initLen);
        assert(afterAppend->GetLength() == initLen + 1);
        delete afterAppend;
    }

    auto* afterPrepend = seq.Prepend(0);
    if (isMutable) {
        assert(seq.GetFirst() == 0);
    }
    else {
        assert(seq.GetFirst() != 0);
        delete afterPrepend;
    }

    ASSERT_THROW(seq.InsertAt(99, -1), std::out_of_range);
    ASSERT_THROW(seq.InsertAt(99, seq.GetLength() + 1), std::out_of_range);

    if (seq.GetLength() >= 3) {
        auto* sub = seq.GetSubsequence(0, 2);
        assert(sub->GetLength() == 2);
        delete sub;
    }
    ASSERT_THROW(seq.GetSubsequence(-1, 1), std::out_of_range);
    ASSERT_THROW(seq.GetSubsequence(0, seq.GetLength() + 1), std::out_of_range);

    SeqType other(seq);
    int len1 = seq.GetLength();
    int len2 = other.GetLength();
    auto* concat = seq.Concat(other);
    assert(concat->GetLength() == len1 + len2);
    if (!isMutable) delete concat;

    auto* mapped = seq.Map([](int x) { return x * 10; });
    assert(mapped->GetLength() == seq.GetLength());
    delete mapped;

    auto* filtered = seq.Where([](int x) { return x > 10; });
    assert(filtered->GetLength() <= seq.GetLength());
    delete filtered;

    int sum = seq.Reduce([](int a, int b) { return a + b; }, 0);
    assert(sum >= 0);

    if (seq.GetLength() > 0)
        assert(seq[0] == seq.GetFirst());
    ASSERT_THROW(seq[-1], std::out_of_range);

    auto* clone = seq.Clone();
    assert(clone->GetLength() == seq.GetLength());
    delete clone;

    std::cout << name << " tests passed.\n";
}

void TestArraySequence() {
    int data[] = { 1, 2, 3 };
    MutableArraySequence<int> mut(data, 3);
    TestArraySequenceCommon(mut, "MutableArraySequence", true);

    ImmutableArraySequence<int> imm(data, 3);
    TestArraySequenceCommon(imm, "ImmutableArraySequence", false);

    MutableArraySequence<int> mut2(data, 3);
    mut2[1] = 99;
    assert(mut2[1] == 99);
    const auto& cmut = mut2;
    assert(cmut[0] == 1);

    std::cout << "ArraySequence tests passed.\n";
}