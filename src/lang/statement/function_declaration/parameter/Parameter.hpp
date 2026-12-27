#pragma once

#include <string>
#include <stdexcept>

#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/statement/function_declaration/parameter/ParameterBase.h"


template <class T>
class Parameter: public ParameterBase {
private:
    // pointing to the variable used 
    // in the function body, never copying it
    VariableBase<T>* parameter = nullptr;
    bool isConstant = false;

public:
    Parameter(VariableBase<T>* parameter, const bool isConstant);

    const std::string getParameterName() const override;
    bool getIsConstant() const override;
    ParameterBase* clone() const override;
};

template <class T>
Parameter<T>::Parameter(VariableBase<T>* parameter, const bool isConstant):
    ParameterBase() {
    if (!parameter) {
        throw std::runtime_error("Nullptr detected");
    }
    this->parameter = parameter;
    this->isConstant = isConstant;
}

template <class T>
const std::string Parameter<T>::getParameterName() const {
    return this->parameter->getVariableName();
}

template <class T>
bool Parameter<T>::getIsConstant() const {
    return this->isConstant;
}

template <class T>
ParameterBase* Parameter<T>::clone() const {
    return new Parameter<T>(*this);
}
