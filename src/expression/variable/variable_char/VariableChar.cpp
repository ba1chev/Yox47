#include <iostream>

#include "src/expression/variable/variable_char/VariableChar.h"
#include "src/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableChar::VariableChar(const std::string& variableName,
    const size_t variableIndex): VariableBase<char>(variableName, variableIndex) {}

void VariableChar::printMethod() const {
    std::cout << "[CHAR][NAME=" << this->variableName << "]";
    std::cout << "[INDEX=" << this->variableIndex << "]" << std::endl;
}

char VariableChar::evaluate(SemanticCallStack& stack) const {
    return (char)stack.getVariable(this->variableIndex);
}

ExpressionBase<char>* VariableChar::clone() const {
    return new VariableChar(*this);
}

VariableType VariableChar::getVariableType() const {
    return VariableType::Char;
}

VariableChar::operator VariableInt() const {
    return VariableInt(this->variableName, this->variableIndex);
}

VariableChar::operator VariableFloat() const {
    return VariableFloat(this->variableName, this->variableIndex);
}

VariableChar::operator VariableBool() const {
    return VariableBool(this->variableName, this->variableIndex);
}
