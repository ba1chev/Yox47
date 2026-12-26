#include <iostream>

#include "src/expression/variable/variable_char/VariableChar.h"
#include "src/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableInt::VariableInt(const std::string& variableName,
    const int variableValue): VariableNumBase(variableName, variableValue) {}
    
void VariableInt::printMethod() const {
    std::cout << "[INT][NAME=" << this->variableName << "]";
    std::cout << "[VALUE=" << this->variableValue << "]" << std::endl;
}

ExpressionBase<int>* VariableInt::clone() const {
    return new VariableInt(*this);
}

VariableType VariableInt::getVariableType() const {
    return VariableType::Num;
}

VariableNumType VariableInt::getVariableNumType() const {
    return VariableNumType::Int;
}

VariableInt::operator VariableFloat() const {
    return VariableFloat(this->variableName,
        float(this->variableValue));
}

VariableInt::operator VariableBool() const {
    return VariableBool(this->variableName,
        bool(this->variableValue));
}

VariableInt::operator VariableChar() const {
    return VariableChar(this->variableName,
        char(this->variableValue));
}
