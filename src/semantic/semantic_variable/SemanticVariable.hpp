#pragma once

#include "src/semantic/semantic_variable/SemanticVariableBase.h"


// the value of one living variable or constant
template <class T>
class SemanticVariable: public SemanticVariableBase {
private:
    T value = T{};

public:
    SemanticVariable(const T& value);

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
