#ifndef LAB2_IMMUTABLEARRAYSEQUENCE_H
#define LAB2_IMMUTABLEARRAYSEQUENCE_H

#include "BaseArraySequence.h"
#include <stdexcept>

template<typename T>
class ImmutableArraySequence : public BaseArraySequence<T> {
public:
    using BaseArraySequence<T>::BaseArraySequence;

    BaseArraySequence<T>* Instance() override {
        return static_cast<BaseArraySequence<T>*>(this->Clone());
    }

    Sequence<T>* Clone() const override {
        return new ImmutableArraySequence<T>(*this);
    }

    Sequence<T>* CreateEmpty() const override {
        return new ImmutableArraySequence<T>();
    }

    Sequence<T>* GetSubsequence(int start, int end) const override {
        size_t sz = this->items->GetSize();
        if (start < 0 || end < start || static_cast<size_t>(end) > sz)
            throw std::out_of_range("Index out of range");
        auto* res = new ImmutableArraySequence<T>();
        res->items->Resize(end - start);
        for (int i = start; i < end; ++i)
            res->items->Set(i - start, this->items->Get(i));
        return res;
    }

    // Только константный operator[] унаследован от Sequence<T>
};

#endif