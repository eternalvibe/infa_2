#ifndef LAB2_MUTABLELISTSEQUENCE_H
#define LAB2_MUTABLELISTSEQUENCE_H

#include "BaseListSequence.h"

template<typename T>
class MutableListSequence : public BaseListSequence<T> {
public:
    using BaseListSequence<T>::BaseListSequence;

    BaseListSequence<T>* Instance() override { return this; }

    Sequence<T>* Clone() const override {
        return new MutableListSequence<T>(*this);
    }

    Sequence<T>* CreateEmpty() const override {
        return new MutableListSequence<T>();
    }

    Sequence<T>* GetSubsequence(int start, int end) const override {
        LinkedList<T>* sub = this->list->GetSubList(start, end);
        return new MutableListSequence<T>(*sub);
    }

    // Метод для установки элемента по индексу (без прямого доступа к ссылке)
    void Set(int index, T value) {
        this->list->Set(index, value);
    }

    // Константный operator[] унаследован от Sequence<T>
};

#endif