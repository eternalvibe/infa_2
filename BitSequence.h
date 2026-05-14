#ifndef LAB2_BITSEQUENCE_H
#define LAB2_BITSEQUENCE_H

#include "Sequence.h"
#include "DynamicArray.h"
#include "Bit.h"
#include <stdexcept>
#include <initializer_list>
#include <algorithm>

class BitSequence : public Sequence<Bit> {
    DynamicArray<uint8_t>* bytes;
    size_t bitLength;

    void resizeBytes(size_t newBitLength) {
        size_t newByteSize = (newBitLength + 7) / 8;
        bytes->Resize(newByteSize);
        // Все новые байты уже инициализированы нулями (Resize вызывает T() для новых элементов)
        bitLength = newBitLength;
    }

    void setBit(size_t index, bool value) {
        if (index >= bitLength) throw std::out_of_range("Bit index out of range");
        size_t byteIdx = index / 8;
        uint8_t bitPos = index % 8;
        if (value)
            (*bytes)[byteIdx] |= (1 << bitPos);
        else
            (*bytes)[byteIdx] &= ~(1 << bitPos);
    }

    bool getBit(size_t index) const {
        if (index >= bitLength) throw std::out_of_range("Bit index out of range");
        size_t byteIdx = index / 8;
        uint8_t bitPos = index % 8;
        return ((*bytes)[byteIdx] >> bitPos) & 1;
    }

    void AppendInternal(Bit item) {
        resizeBytes(bitLength + 1);
        setBit(bitLength - 1, item);
    }

    Sequence<Bit>* CreateEmpty() const override {
        return new BitSequence();
    }

public:
    BitSequence() : bytes(new DynamicArray<uint8_t>(0)), bitLength(0) {}

    BitSequence(const bool* items, size_t count) : bytes(new DynamicArray<uint8_t>(0)), bitLength(0) {
        for (size_t i = 0; i < count; ++i)
            AppendInternal(Bit(items[i]));
    }

    BitSequence(const Bit* items, size_t count) : bytes(new DynamicArray<uint8_t>(0)), bitLength(0) {
        for (size_t i = 0; i < count; ++i)
            AppendInternal(items[i]);
    }

    BitSequence(std::initializer_list<Bit> list) : bytes(new DynamicArray<uint8_t>(0)), bitLength(0) {
        for (const auto& bit : list)
            AppendInternal(bit);
    }

    BitSequence(const BitSequence& other) : bytes(new DynamicArray<uint8_t>(*other.bytes)), bitLength(other.bitLength) {}

    ~BitSequence() { delete bytes; }

    Bit GetFirst() const override {
        if (bitLength == 0) throw std::out_of_range("Empty BitSequence");
        return Bit(getBit(0));
    }

    Bit GetLast() const override {
        if (bitLength == 0) throw std::out_of_range("Empty BitSequence");
        return Bit(getBit(bitLength - 1));
    }

    Bit Get(int index) const override {
        if (index < 0 || static_cast<size_t>(index) >= bitLength)
            throw std::out_of_range("Index out of range");
        return Bit(getBit(index));
    }

    Sequence<Bit>* GetSubsequence(int start, int end) const override {
        if (start < 0 || end < start || static_cast<size_t>(end) > bitLength)
            throw std::out_of_range("Index out of range");
        auto* sub = new BitSequence();
        for (int i = start; i < end; ++i)
            sub->AppendInternal(Get(i));
        return sub;
    }

    int GetLength() const override { return static_cast<int>(bitLength); }

    Sequence<Bit>* Append(Bit item) override {
        AppendInternal(item);
        return this;
    }

    Sequence<Bit>* Prepend(Bit item) override {
        size_t oldLen = bitLength;
        resizeBytes(oldLen + 1);
        for (size_t i = oldLen; i > 0; --i)
            setBit(i, getBit(i - 1));
        setBit(0, item);
        return this;
    }

    Sequence<Bit>* InsertAt(Bit item, int index) override {
        size_t sz = bitLength;
        if (index < 0 || index > static_cast<int>(sz))
            throw std::out_of_range("Index out of range");
        resizeBytes(sz + 1);
        for (size_t i = sz; i > static_cast<size_t>(index); --i)
            setBit(i, getBit(i - 1));
        setBit(index, item);
        return this;
    }

    Sequence<Bit>* Concat(const Sequence<Bit>& other) override {
        size_t oldLen = bitLength;
        size_t otherLen = other.GetLength();
        resizeBytes(oldLen + otherLen);
        for (size_t i = 0; i < otherLen; ++i)
            setBit(oldLen + i, other.Get(i));
        return this;
    }

    Sequence<Bit>* Clone() const override { return new BitSequence(*this); }

    Sequence<Bit>* Map(Bit(*func)(Bit)) override {
        auto* newSeq = new BitSequence();
        for (size_t i = 0; i < bitLength; ++i)
            newSeq->AppendInternal(func(Get(i)));
        return newSeq;
    }

    Sequence<Bit>* Where(bool (*func)(Bit)) override {
        auto* newSeq = new BitSequence();
        for (size_t i = 0; i < bitLength; ++i) {
            Bit val = Get(i);
            if (func(val)) newSeq->AppendInternal(val);
        }
        return newSeq;
    }

    Bit Reduce(Bit(*func)(Bit, Bit), Bit start) override {
        Bit accum = start;
        for (size_t i = 0; i < bitLength; ++i)
            accum = func(accum, Get(i));
        return accum;
    }

    BitSequence* AND(const BitSequence& other) const {
        size_t minBits = std::min(bitLength, other.bitLength);
        BitSequence* res = new BitSequence();
        res->resizeBytes(minBits);
        for (size_t i = 0; i < minBits; ++i)
            res->setBit(i, getBit(i) & other.getBit(i));
        return res;
    }

    BitSequence* OR(const BitSequence& other) const {
        size_t maxBits = std::max(bitLength, other.bitLength);
        BitSequence* res = new BitSequence();
        res->resizeBytes(maxBits);
        for (size_t i = 0; i < maxBits; ++i) {
            bool a = (i < bitLength) ? getBit(i) : false;
            bool b = (i < other.bitLength) ? other.getBit(i) : false;
            res->setBit(i, a | b);
        }
        return res;
    }

    BitSequence* XOR(const BitSequence& other) const {
        size_t maxBits = std::max(bitLength, other.bitLength);
        BitSequence* res = new BitSequence();
        res->resizeBytes(maxBits);
        for (size_t i = 0; i < maxBits; ++i) {
            bool a = (i < bitLength) ? getBit(i) : false;
            bool b = (i < other.bitLength) ? other.getBit(i) : false;
            res->setBit(i, a ^ b);
        }
        return res;
    }

    BitSequence* NOT() const {
        BitSequence* res = new BitSequence();
        res->resizeBytes(bitLength);
        for (size_t i = 0; i < bitLength; ++i)
            res->setBit(i, !getBit(i));
        return res;
    }
};

#endif