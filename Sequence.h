#ifndef LAB2_SEQUENCE_H
#define LAB2_SEQUENCE_H

#include "ICollection.h"
#include <cstddef>

template<typename T>
class Sequence : public virtual ICollection<T> {
public:
    virtual ~Sequence() = default;

    // Декомпозиция
    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(int index) const = 0;
    T Get(size_t index) const override { return Get(static_cast<int>(index)); }
    virtual Sequence<T>* GetSubsequence(int start, int end) const = 0;
    virtual int GetLength() const = 0;
    size_t GetCount() const override { return static_cast<size_t>(GetLength()); }

    // Операции (возвращают новую последовательность)
    virtual Sequence<T>* Append(T item) = 0;
    virtual Sequence<T>* Prepend(T item) = 0;
    virtual Sequence<T>* InsertAt(T item, int index) = 0;
    virtual Sequence<T>* Concat(const Sequence<T>& other) = 0;

    // Map-reduce
    virtual Sequence<T>* Map(T(*func)(T)) = 0;
    virtual Sequence<T>* Where(bool (*func)(T)) = 0;
    virtual T Reduce(T(*func)(T, T), T start) = 0;

    // Создание пустого объекта конкретного типа
    virtual Sequence<T>* CreateEmpty() const = 0;

    // Клонирование
    Sequence<T>* Clone() const override = 0;

    // Оператор индексирования (константный) – универсален для чтения
    T operator[](int index) const { return Get(index); }
};

#endif