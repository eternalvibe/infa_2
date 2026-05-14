#ifndef LAB2_BASEARRAYSEQUENCE_H
#define LAB2_BASEARRAYSEQUENCE_H

#include "Sequence.h"
#include "DynamicArray.h"
#include <stdexcept>

template<typename T>
class BaseArraySequence : public Sequence<T> {
protected:
    DynamicArray<T>* items;

    Sequence<T>* AppendInternal(T item) {
        items->Resize(items->GetSize() + 1);
        items->Set(items->GetSize() - 1, item);
        return this;
    }

    Sequence<T>* PrependInternal(T item) {
        size_t oldSize = items->GetSize();
        items->Resize(oldSize + 1);
        for (size_t i = oldSize; i > 0; --i)
            items->Set(i, items->Get(i - 1));
        items->Set(0, item);
        return this;
    }

    Sequence<T>* InsertAtInternal(T item, int index) {
        size_t sz = items->GetSize();
        if (index < 0 || index > static_cast<int>(sz))
            throw std::out_of_range("Index out of range");
        items->Resize(sz + 1);
        for (size_t i = sz; i > static_cast<size_t>(index); --i)
            items->Set(i, items->Get(i - 1));
        items->Set(index, item);
        return this;
    }

    Sequence<T>* ConcatInternal(const Sequence<T>& other) {
        size_t oldSize = items->GetSize();
        int otherLen = other.GetLength();
        items->Resize(oldSize + otherLen);
        for (int i = 0; i < otherLen; ++i)
            items->Set(oldSize + i, other.Get(i));
        return this;
    }

public:
    BaseArraySequence() : items(new DynamicArray<T>(0)) {}
    BaseArraySequence(T* arr, int count) : items(new DynamicArray<T>(arr, count)) {}
    BaseArraySequence(const DynamicArray<T>& arr) : items(new DynamicArray<T>(arr)) {}
    BaseArraySequence(const BaseArraySequence<T>& other) : items(new DynamicArray<T>(*other.items)) {}
    ~BaseArraySequence() { delete items; }

    T GetFirst() const override {
        if (items->GetSize() == 0) throw std::out_of_range("Empty sequence");
        return items->Get(0);
    }

    T GetLast() const override {
        size_t sz = items->GetSize();
        if (sz == 0) throw std::out_of_range("Empty sequence");
        return items->Get(sz - 1);
    }

    T Get(int index) const override {
        return items->Get(index);
    }

    int GetLength() const override { return static_cast<int>(items->GetSize()); }

    virtual BaseArraySequence<T>* Instance() = 0;
    Sequence<T>* CreateEmpty() const override = 0;
    Sequence<T>* Clone() const override = 0;

    Sequence<T>* Append(T item) override {
        return Instance()->AppendInternal(item);
    }
    Sequence<T>* Prepend(T item) override {
        return Instance()->PrependInternal(item);
    }
    Sequence<T>* InsertAt(T item, int index) override {
        return Instance()->InsertAtInternal(item, index);
    }
    Sequence<T>* Concat(const Sequence<T>& other) override {
        return Instance()->ConcatInternal(other);
    }

    Sequence<T>* Map(T(*func)(T)) override {
        auto* newSeq = static_cast<BaseArraySequence<T>*>(this->CreateEmpty());
        for (size_t i = 0; i < items->GetSize(); ++i)
            newSeq->AppendInternal(func(items->Get(i)));
        return newSeq;
    }

    Sequence<T>* Where(bool (*func)(T)) override {
        auto* newSeq = static_cast<BaseArraySequence<T>*>(this->CreateEmpty());
        for (size_t i = 0; i < items->GetSize(); ++i) {
            T val = items->Get(i);
            if (func(val)) newSeq->AppendInternal(val);
        }
        return newSeq;
    }

    T Reduce(T(*func)(T, T), T start) override {
        T accum = start;
        for (size_t i = 0; i < items->GetSize(); ++i)
            accum = func(accum, items->Get(i));
        return accum;
    }
};

#endif