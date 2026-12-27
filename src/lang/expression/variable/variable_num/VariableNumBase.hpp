#pragma once

#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/expression/variable/variable_num/VariableNumType.h"


template <class T>
class VariableNumBase: public VariableBase<T> {
public:
    VariableNumBase(const std::string& variableName,
        const size_t variableIndex);

    T evaluate(SemanticCallStack& stack) const override;
    virtual VariableNumType getVariableNumType() const = 0;
};

template <class T>
VariableNumBase<T>::VariableNumBase(const std::string& variableName,
    const size_t variableIndex): VariableBase<T>(variableName, variableIndex) {}

template <class T>
T VariableNumBase<T>::evaluate(SemanticCallStack& stack) const {
    return (T)stack.getVariable(this->variableIndex);
}