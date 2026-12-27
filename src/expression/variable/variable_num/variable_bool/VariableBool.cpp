#include <iostream>

#include "src/expression/variable/variable_char/VariableChar.h"
#include "src/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableBool::VariableBool(const std::string& variableName,
    const size_t variableIndex): VariableNumBase(variableName, variableIndex) {}
    
void VariableBool::printMethod() const {
    std::cout << "[BOOL][NAME=" << this->variableName << "]";
    std::cout << "[INDEX=" << this->variableIndex << "]" << std::endl;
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

VariableBool::operator VariableInt() const {
    return VariableInt(this->variableName, this->variableIndex);
}

VariableBool::operator VariableFloat() const {
    return VariableFloat(this->variableName, this->variableIndex);
}

VariableBool::operator VariableChar() const {
    return VariableChar(this->variableName, this->variableIndex);
}
