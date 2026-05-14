#ifndef LAB2_BASELISTSEQUENCE_H
#define LAB2_BASELISTSEQUENCE_H

#include "Sequence.h"
#include "LinkedList.h"
#include <stdexcept>

template<typename T>
class BaseListSequence : public Sequence<T> {
protected:
    LinkedList<T>* list;

    Sequence<T>* AppendInternal(T item) {
        list->Append(item);
        return this;
    }

    Sequence<T>* PrependInternal(T item) {
        list->Prepend(item);
        return this;
    }

    Sequence<T>* InsertAtInternal(T item, int index) {
        list->InsertAt(item, index);
        return this;
    }

    Sequence<T>* ConcatInternal(const Sequence<T>& other) {
        int otherLen = other.GetLength();
        for (int i = 0; i < otherLen; ++i)
            list->Append(other.Get(i));
        return this;
    }

public:
    BaseListSequence() : list(new LinkedList<T>()) {}
    BaseListSequence(T* items, int count) : list(new LinkedList<T>(items, count)) {}
    BaseListSequence(const LinkedList<T>& l) : list(new LinkedList<T>(l)) {}
    BaseListSequence(const BaseListSequence<T>& other) : list(new LinkedList<T>(*other.list)) {}
    ~BaseListSequence() { delete list; }

    T GetFirst() const override { return list->GetFirst(); }
    T GetLast() const override { return list->GetLast(); }
    T Get(int index) const override { return list->Get(index); }

    int GetLength() const override { return static_cast<int>(list->GetLength()); }

    virtual BaseListSequence<T>* Instance() = 0;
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
        auto* newSeq = static_cast<BaseListSequence<T>*>(this->CreateEmpty());
        for (int i = 0; i < GetLength(); ++i)
            newSeq->AppendInternal(func(Get(i)));
        return newSeq;
    }

    Sequence<T>* Where(bool (*func)(T)) override {
        auto* newSeq = static_cast<BaseListSequence<T>*>(this->CreateEmpty());
        for (int i = 0; i < GetLength(); ++i) {
            T val = Get(i);
            if (func(val)) newSeq->AppendInternal(val);
        }
        return newSeq;
    }

    T Reduce(T(*func)(T, T), T start) override {
        T accum = start;
        for (int i = 0; i < GetLength(); ++i)
            accum = func(accum, Get(i));
        return accum;
    }
};

#endif