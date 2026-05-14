#include "MutableArraySequence.h"
#include "ImmutableArraySequence.h"
#include "Algorithms.h"
#include "test_utils.h"
#include <iostream>

void TestAlgorithms() {
    int data[] = { 3, 1, 4, 1, 5 };
    MutableArraySequence<int> seq(data, 5);

    ASSERT_THROW(ComputeMinMaxAvg(*new MutableArraySequence<int>()), std::invalid_argument);
    auto mma = ComputeMinMaxAvg(seq);
    assert(mma.min == 1);
    assert(mma.max == 5);
    assert(mma.avg > 2.7 && mma.avg < 2.9);

    auto* prefixes = AllPrefixes(seq);
    assert(prefixes->GetLength() == 5);
    assert((*prefixes)[0]->GetLength() == 1);
    assert((*prefixes)[4]->GetLength() == 5);
    for (int i = 0; i < prefixes->GetLength(); ++i) delete (*prefixes)[i];
    delete prefixes;

    auto* suffixes = AllSuffixes(seq);
    assert(suffixes->GetLength() == 5);
    assert((*suffixes)[0]->GetLength() == 5);
    assert((*suffixes)[4]->GetLength() == 1);
    for (int i = 0; i < suffixes->GetLength(); ++i) delete (*suffixes)[i];
    delete suffixes;

    auto* emptySeq = new ImmutableArraySequence<int>();
    auto* emptyPref = AllPrefixes(*emptySeq);
    assert(emptyPref->GetLength() == 0);
    delete emptyPref;
    delete emptySeq;

    std::cout << "Algorithms tests passed.\n";
}