#include <iostream>

#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableFloat::VariableFloat(const std::string& variableName,
    const float variableValue): VariableNumBase(variableName, variableValue) {}
    
void VariableFloat::printMethod() const {
    std::cout << "[FLOAT][NAME=" << this->variableName << "]";
    std::cout << "[VALUE=" << this->variableValue << "]" << std::endl;
}

ExpressionBase<float>* VariableFloat::clone() const {
    return new VariableFloat(*this);
}

VariableType VariableFloat::getVariableType() const {
    return VariableType::Num;
}

VariableNumType VariableFloat::getVariableNumType() const {
    return VariableNumType::Float;
}