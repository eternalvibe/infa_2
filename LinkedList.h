#ifndef LAB2_LINKEDLIST_H
#define LAB2_LINKEDLIST_H

#include "ICollection.h"
#include <cstddef>
#include <stdexcept>

template<typename T>
class LinkedList : public ICollection<T> {
private:
    struct Node {
        T value;
        Node* next;
        Node(T val, Node* nxt = nullptr) : value(val), next(nxt) {}
    };

    Node* head;
    Node* tail;
    size_t length;

    void CopyFrom(const LinkedList<T>& other) {
        head = tail = nullptr;
        length = 0;
        Node* cur = other.head;
        while (cur) {
            AppendInternal(cur->value);
            cur = cur->next;
        }
    }

    void AppendInternal(T item) {
        Node* newNode = new Node(item);
        if (!head) head = tail = newNode;
        else {
            tail->next = newNode;
            tail = newNode;
        }
        ++length;
    }

    void PrependInternal(T item) {
        Node* newNode = new Node(item, head);
        head = newNode;
        if (!tail) tail = head;
        ++length;
    }

    void InsertAtInternal(T item, size_t index) {
        if (index == 0) PrependInternal(item);
        else if (index == length) AppendInternal(item);
        else {
            Node* prev = head;
            for (size_t i = 0; i < index - 1; ++i) prev = prev->next;
            Node* newNode = new Node(item, prev->next);
            prev->next = newNode;
            ++length;
        }
    }

public:
    LinkedList(T* items, size_t count) : head(nullptr), tail(nullptr), length(0) {
        for (size_t i = 0; i < count; ++i) AppendInternal(items[i]);
    }

    LinkedList() : head(nullptr), tail(nullptr), length(0) {}

    LinkedList(const LinkedList<T>& other) : head(nullptr), tail(nullptr), length(0) {
        CopyFrom(other);
    }

    LinkedList(LinkedList<T>&& other) noexcept : head(other.head), tail(other.tail), length(other.length) {
        other.head = other.tail = nullptr;
        other.length = 0;
    }

    LinkedList& operator=(const LinkedList<T>& other) {
        if (this != &other) {
            Clear();
            CopyFrom(other);
        }
        return *this;
    }

    void Clear() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head = tail = nullptr;
        length = 0;
    }

    ~LinkedList() { Clear(); }

    T GetFirst() const {
        if (!head) throw std::out_of_range("Empty list");
        return head->value;
    }

    T GetLast() const {
        if (!tail) throw std::out_of_range("Empty list");
        return tail->value;
    }

    T Get(size_t index) const override {
        if (index >= length) throw std::out_of_range("Index out of range");
        Node* cur = head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        return cur->value;
    }

    void Set(int index, T value) {
        if (index < 0 || static_cast<size_t>(index) >= length)
            throw std::out_of_range("Index out of range");
        Node* cur = head;
        for (int i = 0; i < index; ++i) cur = cur->next;
        cur->value = value;
    }

    LinkedList<T>* GetSubList(size_t startIndex, size_t endIndex) const {
        if (startIndex > endIndex || endIndex > length)
            throw std::out_of_range("Index out of range");
        LinkedList<T>* sub = new LinkedList<T>();
        Node* cur = head;
        for (size_t i = 0; i < startIndex; ++i) cur = cur->next;
        for (size_t i = startIndex; i < endIndex; ++i) {
            sub->AppendInternal(cur->value);
            cur = cur->next;
        }
        return sub;
    }

    size_t GetLength() const { return length; }
    size_t GetCount() const override { return length; }

    ICollection<T>* Clone() const override { return new LinkedList<T>(*this); }

    void Append(T item) { AppendInternal(item); }
    void Prepend(T item) { PrependInternal(item); }

    void InsertAt(T item, size_t index) {
        if (index > length) throw std::out_of_range("Index out of range");
        InsertAtInternal(item, index);
    }

    LinkedList<T>* Concat(const LinkedList<T>& other) {
        LinkedList<T>* result = new LinkedList<T>(*this);
        Node* cur = other.head;
        while (cur) {
            result->AppendInternal(cur->value);
            cur = cur->next;
        }
        return result;
    }
};

#endif