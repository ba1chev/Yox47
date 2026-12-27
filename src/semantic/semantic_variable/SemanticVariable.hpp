#pragma once

#include "src/semantic/semantic_variable/SemanticVariableBase.h"


// the value of one living variable or constant
template <class T>
class SemanticVariable: public SemanticVariableBase {
private:
    T value = T{};

public:
    SemanticVariable(const T& value);

    operator int() const override;
    operator float() const override;
    operator char() const override;
    operator bool() const override;

    const T& getValue() const;
    void setValue(const T& value);
    SemanticVariableBase* clone() const override;
};

template <class T>
SemanticVariable<T>::SemanticVariable(const T& value):
    SemanticVariableBase() {
    this->value = value;
}

template <class T>
SemanticVariable<T>::operator int() const {
    return int(this->value);
}

template <class T>
SemanticVariable<T>::operator float() const {
    return float(this->value);
}

template <class T>
SemanticVariable<T>::operator char() const {
    return char(this->value);
}

template <class T>
SemanticVariable<T>::operator bool() const {
    return bool(this->value);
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
SemanticVariableBase* SemanticVariable<T>::clone() const {
    return new SemanticVariable<T>(*this);
}
