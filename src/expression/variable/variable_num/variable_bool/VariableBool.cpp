#include <iostream>

#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"


VariableBool::VariableBool(const std::string& variableName,
    const bool variableValue): VariableNumBase(variableName, variableValue) {}
    
void VariableBool::printMethod() const {
    std::cout << "[BOOL][NAME=" << this->variableName << "]";
    std::cout << "[VALUE=" << (this->variableValue ? "true" : "false") << "]" << std::endl;
}

ExpressionBase<bool>* VariableBool::clone() const {
    return new VariableBool(*this);
}

VariableType VariableBool::getVariableType() const {
    return VariableType::Num;
}

VariableNumType VariableBool::getVariableNumType() const {
    return VariableNumType::Bool;
}