#pragma once

#include <limits>
#include <string>
#include <cstddef>
#include <stdexcept>
#include <type_traits>


// the operations with int are calculated in a bigger
// type so the result can be checked before it is stored
template <class T>
using BiggerNumber = typename std::conditional<
    std::is_same<T, int>::value, long long, T>::type;

template <class R, class T>
bool isInRange(const T value) {
    if constexpr (std::is_floating_point<T>::value) {
        // the part after the point is removed
        // so 2147483647.5 can still be int
        return double(value) > double(std::numeric_limits<R>::min()) - 1.0 &&
            double(value) < double(std::numeric_limits<R>::max()) + 1.0;
    } else if constexpr (std::is_same<R, size_t>::value) {
        // a negative number starts again from the biggest one as in C++
        return true;
    } else if constexpr (std::is_same<T, size_t>::value) {
        return value <= size_t(std::numeric_limits<R>::max());
    } else {
        return (long long)value >= (long long)std::numeric_limits<R>::min() &&
            (long long)value <= (long long)std::numeric_limits<R>::max();
    }
}

// R is the type after the cast
template <class R, class T>
R castNumber(const T value) {
    // everything can be float or bool
    if constexpr (std::is_same<R, int>::value ||
        std::is_same<R, size_t>::value || std::is_same<R, char>::value) {
        if (!isInRange<R>(value)) {
            std::string type = "int_t";
            if constexpr (std::is_same<R, size_t>::value) {
                type = "size_t";
            } else if constexpr (std::is_same<R, char>::value) {
                type = "char_t";
            }
            throw std::runtime_error("Too big or too small number for " + type);
        }
    }
    return R(value);
}
