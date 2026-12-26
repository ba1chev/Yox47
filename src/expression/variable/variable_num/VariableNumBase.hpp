#pragma once

#include <stdexcept>

#include "src/expression/variable/VariableBase.hpp"
#include "src/expression/variable/variable_num/VariableNumType.h"


template <class T>
class VariableNumBase: public VariableBase<T> {
protected:
    T variableValue = T{};

public:
    VariableNumBase(const std::string& variableName,
        const T& variableValue);

    VariableNumBase& operator += (const VariableNumBase& other);
    VariableNumBase& operator -= (const VariableNumBase& other);
    VariableNumBase& operator *= (const VariableNumBase& other);
    VariableNumBase& operator /= (const VariableNumBase& other);
    
    const T& getVariableValue() const;
    T evaluate() const override;
    virtual VariableNumType getVariableNumType() const = 0;
};

template <class T>
VariableNumBase<T>::VariableNumBase(const std::string& variableName,
    const T& variableValue): VariableBase<T>(variableName) {
    this->variableValue = variableValue;
}

template <class T>
VariableNumBase<T>& VariableNumBase<T>::operator += (const VariableNumBase& other) {
    this->variableValue += other.variableValue;
    return *this;
}

template <class T>
VariableNumBase<T>& VariableNumBase<T>::operator -= (const VariableNumBase& other) {
    this->variableValue -= other.variableValue;
    return *this;
}

template <class T>
VariableNumBase<T>& VariableNumBase<T>::operator *= (const VariableNumBase& other) {
    this->variableValue *= other.variableValue;
    return *this;
}

template <class T>
VariableNumBase<T>& VariableNumBase<T>::operator /= (const VariableNumBase& other) {
    if (!other.variableValue) {
        throw std::runtime_error("Cannot devide by zero");
    }
    this->variableValue /= other.variableValue;
    return *this;
}

template <class T>
const T& VariableNumBase<T>::getVariableValue() const {
    return this->variableValue;
}

template <class T>
VariableNumBase<T>* operator + (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    VariableNumBase<T>* result = static_cast<VariableNumBase<T>*>(left.clone());
    *result += right;
    return result;
}

template <class T>
VariableNumBase<T>* operator - (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    VariableNumBase<T>* result = static_cast<VariableNumBase<T>*>(left.clone());
    *result -= right;
    return result;
}

template <class T>
VariableNumBase<T>* operator * (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    VariableNumBase<T>* result = static_cast<VariableNumBase<T>*>(left.clone());
    *result *= right;
    return result;
}

template <class T>
VariableNumBase<T>* operator / (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    if (!right.getVariableValue()) {
        throw std::runtime_error("Cannot devide by zero");
    }
    VariableNumBase<T>* result = static_cast<VariableNumBase<T>*>(left.clone());
    *result /= right;
    return result;
}

template <class T>
bool operator < (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    return left.getVariableValue() < right.getVariableValue();
}

template <class T>
bool operator <= (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    return left.getVariableValue() <= right.getVariableValue();
}

template <class T>
bool operator > (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    return left.getVariableValue() > right.getVariableValue();
}

template <class T>
bool operator >= (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    return left.getVariableValue() >= right.getVariableValue();
}

template <class T>
bool operator != (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    return left.getVariableValue() != right.getVariableValue();
}

template <class T>
bool operator == (const VariableNumBase<T>& left, const VariableNumBase<T>& right) {
    return left.getVariableValue() == right.getVariableValue();
}

template <class T>
T VariableNumBase<T>::evaluate() const {
    return this->variableValue;
}