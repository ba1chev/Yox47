#pragma once

#include <cstddef>
#include <cstring>
#include <type_traits>


// the C++ type of a value, known while the program is compiled
enum class ValueType {
    Void = 0,
    Int = 1,
    Size = 2,
    Float = 3,
    Char = 4,
    Bool = 5,
    // the streams, the arrays and the structures
    Pointer = 6
};

template <class T>
ValueType getValueType() {
    if constexpr (std::is_void<T>::value) {
        return ValueType::Void;
    } else if constexpr (std::is_same<T, int>::value) {
        return ValueType::Int;
    } else if constexpr (std::is_same<T, size_t>::value) {
        return ValueType::Size;
    } else if constexpr (std::is_same<T, float>::value) {
        return ValueType::Float;
    } else if constexpr (std::is_same<T, char>::value) {
        return ValueType::Char;
    } else if constexpr (std::is_same<T, bool>::value) {
        return ValueType::Bool;
    } else {
        return ValueType::Pointer;
    }
}

// the bits of a number as they are placed in a register
template <class T>
size_t getNumberBits(const T& value) {
    if constexpr (std::is_integral<T>::value) {
        return size_t(value);
    } else {
        size_t bits = 0;
        static_assert(sizeof(T) <= sizeof(bits), "The value does not fit in a register");
        std::memcpy(&bits, &value, sizeof(T));
        return bits;
    }
}
