#ifndef LAB2_BIT_H
#define LAB2_BIT_H

#include <iostream>

class Bit {
    bool value;
public:
    Bit() : value(false) {}
    Bit(bool v) : value(v) {}
    Bit(int v) : value(v != 0) {}

    operator bool() const { return value; }

    Bit operator&(const Bit& other) const { return Bit(value & other.value); }
    Bit operator|(const Bit& other) const { return Bit(value | other.value); }
    Bit operator^(const Bit& other) const { return Bit(value ^ other.value); }
    Bit operator!() const { return Bit(!value); }

    bool operator==(const Bit& other) const { return value == other.value; }
    bool operator!=(const Bit& other) const { return value != other.value; }

    friend std::ostream& operator<<(std::ostream& os, const Bit& b) {
        os << (b.value ? '1' : '0');
        return os;
    }
};

#endif