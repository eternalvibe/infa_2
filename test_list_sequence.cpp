#include "MutableListSequence.h"
#include "ImmutableListSequence.h"
#include "test_utils.h"
#include <iostream>

template<typename SeqType>
void TestListSequenceCommon(SeqType& seq, const char* name, bool isMutable) {
    SeqType empty;
    assert(empty.GetLength() == 0);
    ASSERT_THROW(empty.GetFirst(), std::out_of_range);
    ASSERT_THROW(empty.GetLast(), std::out_of_range);

    int oldLen = seq.GetLength();
    auto* afterAppend = seq.Append(999);
    if (isMutable) {
        assert(seq.GetLength() == oldLen + 1);
    }
    else {
        assert(seq.GetLength() == oldLen);
        delete afterAppend;
    }

    auto* afterPrepend = seq.Prepend(-1);
    if (isMutable) {
        assert(seq.GetFirst() == -1);
    }
    else {
        assert(seq.GetFirst() != -1);
        delete afterPrepend;
    }

    ASSERT_THROW(seq.InsertAt(0, -2), std::out_of_range);
    ASSERT_THROW(seq.InsertAt(0, seq.GetLength() + 5), std::out_of_range);

    if (seq.GetLength() >= 2) {
        auto* sub = seq.GetSubsequence(0, 1);
        assert(sub->GetLength() == 1);
        delete sub;
    }
    ASSERT_THROW(seq.GetSubsequence(0, seq.GetLength() + 1), std::out_of_range);

    SeqType other(seq);
    int len1 = seq.GetLength();
    int len2 = other.GetLength();
    auto* concat = seq.Concat(other);
    assert(concat->GetLength() == len1 + len2);
    if (!isMutable) delete concat;

    auto* mapped = seq.Map([](int x) { return x + 1; });
    assert(mapped->GetLength() == seq.GetLength());
    delete mapped;

    int sum = seq.Reduce([](int a, int b) { return a + b; }, 0);
    assert(sum >= 0);

    auto* clone = seq.Clone();
    assert(clone->GetLength() == seq.GetLength());
    delete clone;

    if (seq.GetLength() > 0) assert(seq[0] == seq.GetFirst());

    std::cout << name << " tests passed.\n";
}

void TestListSequence() {
    int data[] = { 5, 6, 7 };
    MutableListSequence<int> mut(data, 3);
    TestListSequenceCommon(mut, "MutableListSequence", true);

    ImmutableListSequence<int> imm(data, 3);
    TestListSequenceCommon(imm, "ImmutableListSequence", false);

    MutableListSequence<int> mutSet(data, 3);
    mutSet.Set(1, 99);
    assert(mutSet.Get(1) == 99);
    ASSERT_THROW(mutSet.Set(-1, 0), std::out_of_range);

    std::cout << "ListSequence tests passed.\n";
}