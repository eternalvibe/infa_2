#ifndef LAB2_MUTABLEARRAYSEQUENCE_H
#define LAB2_MUTABLEARRAYSEQUENCE_H

#include "BaseArraySequence.h"
#include <stdexcept>

template<typename T>
class MutableArraySequence : public BaseArraySequence<T> {
public:
    using BaseArraySequence<T>::BaseArraySequence;

    BaseArraySequence<T>* Instance() override { return this; }

    Sequence<T>* Clone() const override {
        return new MutableArraySequence<T>(*this);
    }

    Sequence<T>* CreateEmpty() const override {
        return new MutableArraySequence<T>();
    }

    Sequence<T>* GetSubsequence(int start, int end) const override {
        size_t sz = this->items->GetSize();
        if (start < 0 || end < start || static_cast<size_t>(end) > sz)
            throw std::out_of_range("Index out of range");
        auto* res = new MutableArraySequence<T>();
        res->items->Resize(end - start);
        for (int i = start; i < end; ++i)
            res->items->Set(i - start, this->items->Get(i));
        return res;
    }

    // Ќеконстантный оператор[] дл€ записи и чтени€
    T& operator[](int index) {
        return (*this->items)[index];
    }

    const T& operator[](int index) const {
        return (*this->items)[index];
    }
};

#endif