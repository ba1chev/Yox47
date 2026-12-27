#pragma once

#include <ios>
#include <istream>
#include <stdexcept>
#include <type_traits>

#include "src/lang/semantic/semantic_variable/InputError.h"
#include "src/lang/semantic/semantic_variable/CastNumber.hpp"
#include "src/lang/semantic/semantic_variable/SemanticVariableBase.h"


// the value of one living variable or constant
template <class T>
class SemanticVariable: public SemanticVariableBase {
private:
    T value = T{};

    // only numbers, char and bool can be casted
    template <class V>
    V castValue() const;

public:
    SemanticVariable(const T& value);

    operator int() const override;
    operator size_t() const override;
    operator float() const override;
    operator char() const override;
    operator bool() const override;

    const T& getValue() const;
    void setValue(const T& value);
    void write(std::ostream& os) const override;
    void read(std::istream& is) override;
    SemanticVariableBase* clone() const override;
};

template <class T>
SemanticVariable<T>::SemanticVariable(const T& value):
    SemanticVariableBase() {
    this->value = value;
}

template <class T>
template <class V>
V SemanticVariable<T>::castValue() const {
    if constexpr (std::is_arithmetic<T>::value) {
        return castNumber<V>(this->value);
    } else {
        throw std::runtime_error("The value cannot be casted");
    }
}

template <class T>
SemanticVariable<T>::operator int() const {
    return this->template castValue<int>();
}

template <class T>
SemanticVariable<T>::operator size_t() const {
    return this->template castValue<size_t>();
}

template <class T>
SemanticVariable<T>::operator float() const {
    return this->template castValue<float>();
}

template <class T>
SemanticVariable<T>::operator char() const {
    return this->template castValue<char>();
}

template <class T>
SemanticVariable<T>::operator bool() const {
    return this->template castValue<bool>();
}

template <class T>
const T& SemanticVariable<T>::getValue() const {
    return this->value;
}

template <class T>
void SemanticVariable<T>::setValue(const T& value) {
    this->value = value;
}

template <class T>
void SemanticVariable<T>::write(std::ostream& os) const {
    if constexpr (std::is_same<T, bool>::value) {
        if (this->value) {
            os << "true";
        } else {
            os << "false";
        }
    } else if constexpr (std::is_pointer<T>::value) {
        throw std::runtime_error("The value cannot be printed");
    } else {
        os << this->value;
    }
}

template <class T>
void SemanticVariable<T>::read(std::istream& is) {
    if constexpr (std::is_pointer<T>::value) {
        throw std::runtime_error("The value cannot be read");
    } else {
        // reading in a new value so the old one
        // stays the same if the input is wrong
        T newValue = T{};
        if constexpr (std::is_same<T, bool>::value) {
            // expecting the words true and false
            const std::ios::fmtflags oldFlags = is.flags();
            is >> std::boolalpha >> newValue;
            is.flags(oldFlags);
        } else {
            if constexpr (std::is_same<T, size_t>::value) {
                // a negative number is not a size
                is >> std::ws;
                if (is.peek() == '-') {
                    is.setstate(std::ios::failbit);
                }
            }
            is >> newValue;
        }
        if (!is) {
            throw InputError();
        }
        this->value = newValue;
    }
}

template <class T>
SemanticVariableBase* SemanticVariable<T>::clone() const {
    return new SemanticVariable<T>(*this);
}
