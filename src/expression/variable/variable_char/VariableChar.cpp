#include <iostream>

#include "src/expression/variable/variable_char/VariableChar.h"
#include "src/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableChar::VariableChar(const std::string& variableName,
    const char& variableValue): VariableBase<char>(variableName) {
    this->variableValue = variableValue;
}

void VariableChar::printMethod() const {
    std::cout << "[CHAR][NAME=" << this->variableName << "]";
    std::cout << "[VALUE=" << this->variableValue << "]" << std::endl;
}

char VariableChar::evaluate(SemanticCallStack& stack) const {
    return this->variableValue;
}

ExpressionBase<char>* VariableChar::clone() const {
    return new VariableChar(*this);
}

VariableType VariableChar::getVariableType() const {
    return VariableType::Char;
}

VariableChar::operator VariableInt() const {
    return VariableInt(this->variableName,
        int(this->variableValue));
}

VariableChar::operator VariableFloat() const {
    return VariableFloat(this->variableName,
        float(this->variableValue));
}

VariableChar::operator VariableBool() const {
    return VariableBool(this->variableName,
        bool(this->variableValue));
}
