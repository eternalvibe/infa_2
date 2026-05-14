#include "MutableArraySequence.h"
#include "MapReduceOps.h"
#include "test_utils.h"
#include <iostream>

// Вспомогательная функция для теста FlatMap (дублирование элемента)
Sequence<int>* duplicateElement(const int& x) {
    auto* s = new MutableArraySequence<int>();
    s->Append(x);
    s->Append(x);
    return s;
}

void TestMapReduceOps() {
    int data[] = { 1, 2, 3, 4, 5 };
    MutableArraySequence<int> seq(data, 5);

    auto* skipAll = mapreduce::Skip(seq, 10);
    assert(skipAll->GetLength() == 0);
    delete skipAll;
    auto* skipNeg = mapreduce::Skip(seq, -5);
    assert(skipNeg->GetLength() == seq.GetLength());
    delete skipNeg;

    auto* sliced = mapreduce::Slice(seq, 1, 2);
    assert(sliced->GetLength() == 3);
    assert((*sliced)[1] == 4);
    delete sliced;
    auto* slicedNeg = mapreduce::Slice(seq, -2, 1);
    assert(slicedNeg->GetLength() == 4);
    assert((*slicedNeg)[3] == 5);
    delete slicedNeg;
    int replData[] = { 9, 10 };
    MutableArraySequence<int> replacement(replData, 2);
    auto* slicedReplace = mapreduce::Slice(seq, 1, 2, &replacement);
    assert(slicedReplace->GetLength() == 5);
    assert((*slicedReplace)[1] == 9);
    delete slicedReplace;

    auto* split = mapreduce::Split(seq, 3);
    assert(split->GetLength() == 2);
    assert((*split)[0]->GetLength() == 2);
    assert((*split)[1]->GetLength() == 2);
    for (int i = 0; i < split->GetLength(); ++i) delete (*split)[i];
    delete split;

    MutableArraySequence<int> seq2(data, 3);
    auto* zipped = mapreduce::Zip(seq, seq2);
    assert(zipped->GetLength() == 3);
    assert((*zipped)[0].first == 1 && (*zipped)[0].second == 1);
    auto unzipped = mapreduce::Unzip(*zipped);
    assert(unzipped.first->GetLength() == 3);
    assert(unzipped.second->GetLength() == 3);
    delete unzipped.first;
    delete unzipped.second;
    delete zipped;

    auto* flatMapped = mapreduce::FlatMap(seq, duplicateElement);
    assert(flatMapped->GetLength() == 2 * seq.GetLength());
    delete flatMapped;

    auto* rangeSeq = mapreduce::Range(10, 0);
    assert(rangeSeq->GetLength() == 0);
    delete rangeSeq;
    auto* rangeSeq2 = mapreduce::Range(5, 3);
    assert((*rangeSeq2)[0] == 5 && (*rangeSeq2)[2] == 7);
    delete rangeSeq2;

    std::cout << "MapReduceOps tests passed.\n";
}