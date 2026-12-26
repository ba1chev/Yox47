#include <iostream>

#include "src/expression/variable/variable_char/VariableChar.h"


VariableChar::VariableChar(const std::string& variableName,
    const char& variableValue): VariableBase<char>(variableName) {
    this->variableValue = variableValue;
}

void VariableChar::printMethod() const {
    std::cout << "[CHAR][NAME=" << this->variableName << "]";
    std::cout << "[VALUE=" << this->variableValue << "]" << std::endl;
}

char VariableChar::evaluate() const {
    return this->variableValue;
}

ExpressionBase<char>* VariableChar::clone() const {
    return new VariableChar(*this);
}

VariableType VariableChar::getVariableType() const {
    return VariableType::Char;
}