#pragma once

#include "string"

#include "src/expression/ExpressionBase.hpp"
#include "src/expression/variable/VariableType.h"


template <class T>
class VariableBase: public ExpressionBase<T> {
protected:
    std::string variableName = "";

public:
    VariableBase(const std::string& variableName);

    const std::string getVariableName() const;
    ExpressionType getExpessionType() const override;
    virtual VariableType getVariableType() const = 0;
};

template <class T>
VariableBase<T>::VariableBase(const std::string& variableName):
    ExpressionBase<T>() {
    this->variableName = variableName;
}

template <class T>
ExpressionType VariableBase<T>::getExpessionType() const {
    return ExpressionType::Varibale;
}

template <class T>
const std::string VariableBase<T>::getVariableName() const {
    return this->variableName;
}