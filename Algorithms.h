#ifndef LAB2_ALGORITHMS_H
#define LAB2_ALGORITHMS_H

#include "Sequence.h"
#include "MutableArraySequence.h"
#include <stdexcept>

template<typename T>
struct MinMaxAvg {
    T min;
    T max;
    double avg;
};

template<typename T>
MinMaxAvg<T> ComputeMinMaxAvg(const Sequence<T>& seq) {
    if (seq.GetLength() == 0) throw std::invalid_argument("Empty sequence");
    MinMaxAvg<T> result;
    result.min = result.max = seq[0];
    double sum = 0;
    for (int i = 0; i < seq.GetLength(); ++i) {
        T val = seq[i];
        if (val < result.min) result.min = val;
        if (val > result.max) result.max = val;
        sum += val;
    }
    result.avg = sum / seq.GetLength();
    return result;
}

template<typename T>
Sequence<Sequence<T>*>* AllPrefixes(const Sequence<T>& seq) {
    auto* prefixes = new MutableArraySequence<Sequence<T>*>();
    for (int i = 1; i <= seq.GetLength(); ++i) {
        auto* pref = seq.GetSubsequence(0, i);
        prefixes->Append(pref);
    }
    return prefixes;
}

template<typename T>
Sequence<Sequence<T>*>* AllSuffixes(const Sequence<T>& seq) {
    auto* suffixes = new MutableArraySequence<Sequence<T>*>();
    for (int i = 0; i < seq.GetLength(); ++i) {
        auto* suff = seq.GetSubsequence(i, seq.GetLength());
        suffixes->Append(suff);
    }
    return suffixes;
}

#endif