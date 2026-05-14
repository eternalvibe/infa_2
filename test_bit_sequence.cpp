#include "BitSequence.h"
#include "test_utils.h"
#include <iostream>

void TestBitSequence() {
    BitSequence empty;
    assert(empty.GetLength() == 0);
    ASSERT_THROW(empty.GetFirst(), std::out_of_range);
    ASSERT_THROW(empty.GetLast(), std::out_of_range);

    Bit bitData[] = { Bit(1), Bit(0), Bit(1) };
    BitSequence bs(bitData, 3);
    assert(bs.GetLength() == 3);
    assert(bs.GetFirst() == Bit(1));
    assert(bs.GetLast() == Bit(1));

    bs.Append(Bit(0));
    assert(bs.GetLast() == Bit(0));
    bs.Prepend(Bit(0));
    assert(bs.GetFirst() == Bit(0));
    bs.InsertAt(Bit(1), 2);
    assert(bs.Get(2) == Bit(1));

    auto* sub = bs.GetSubsequence(1, 3);
    assert(sub->GetLength() == 2);
    delete sub;

    BitSequence other(bitData, 2);
    size_t len1 = bs.GetLength();
    size_t len2 = other.GetLength();
    auto* concat = bs.Concat(other);
    assert(concat->GetLength() == len1 + len2);

    auto* mapped = bs.Map([](Bit b) { return !b; });
    assert(mapped->GetLength() == bs.GetLength());
    delete mapped;

    auto* filtered = bs.Where([](Bit b) { return b == Bit(1); });
    assert(filtered->GetLength() > 0);
    delete filtered;

    Bit reduced = bs.Reduce([](Bit a, Bit b) { return a | b; }, Bit(0));
    assert(reduced == Bit(1));

    Bit bitsA[] = { 1, 0, 1 };
    Bit bitsB[] = { 0, 1, 1 };
    BitSequence a(bitsA, 3);
    BitSequence b(bitsB, 3);

    auto* andRes = a.AND(b);
    assert((*andRes)[0] == Bit(0) && (*andRes)[1] == Bit(0) && (*andRes)[2] == Bit(1));
    delete andRes;

    auto* orRes = a.OR(b);
    assert((*orRes)[0] == Bit(1) && (*orRes)[1] == Bit(1) && (*orRes)[2] == Bit(1));
    delete orRes;

    auto* xorRes = a.XOR(b);
    assert((*xorRes)[0] == Bit(1) && (*xorRes)[1] == Bit(1) && (*xorRes)[2] == Bit(0));
    delete xorRes;

    auto* notRes = a.NOT();
    assert((*notRes)[0] == Bit(0) && (*notRes)[1] == Bit(1) && (*notRes)[2] == Bit(0));
    delete notRes;

    Bit bitsShort[] = { 1, 1 };
    BitSequence shortSeq(bitsShort, 2);
    auto* andDiff = a.AND(shortSeq);
    assert(andDiff->GetLength() == 2);
    delete andDiff;

    auto* notEmpty = empty.NOT();
    assert(notEmpty->GetLength() == 0);
    delete notEmpty;

    std::cout << "BitSequence tests passed.\n";
}