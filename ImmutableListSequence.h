#ifndef LAB2_IMMUTABLELISTSEQUENCE_H
#define LAB2_IMMUTABLELISTSEQUENCE_H

#include "BaseListSequence.h"

template<typename T>
class ImmutableListSequence : public BaseListSequence<T> {
public:
    using BaseListSequence<T>::BaseListSequence;

    BaseListSequence<T>* Instance() override {
        return static_cast<BaseListSequence<T>*>(this->Clone());
    }

    Sequence<T>* Clone() const override {
        return new ImmutableListSequence<T>(*this);
    }

    Sequence<T>* CreateEmpty() const override {
        return new ImmutableListSequence<T>();
    }

    Sequence<T>* GetSubsequence(int start, int end) const override {
        LinkedList<T>* sub = this->list->GetSubList(start, end);
        return new ImmutableListSequence<T>(*sub);
    }

    // Только константный operator[] унаследован от Sequence<T>
};

#endif