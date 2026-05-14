#ifndef LAB2_TUPLE_H
#define LAB2_TUPLE_H

template<typename T1, typename T2>
struct Tuple {
    T1 first;
    T2 second;
    Tuple() = default;
    Tuple(T1 f, T2 s) : first(f), second(s) {}
};

#endif