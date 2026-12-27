#include <iostream>

#include "src/expression/variable/variable_char/VariableChar.h"
#include "src/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableBool::VariableBool(const std::string& variableName,
    const bool variableValue): VariableNumBase(variableName, variableValue) {}
    
void VariableBool::printMethod() const {
    std::cout << "[BOOL][NAME=" << this->variableName << "]";
    if (this->variableValue) {
        std::cout << "[VALUE=true]" << std::endl;
    } else {
        std::cout << "[VALUE=false]" << std::endl;
    }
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
    return VariableInt(this->variableName,
        int(this->variableValue));
}

VariableBool::operator VariableFloat() const {
    return VariableFloat(this->variableName,
        float(this->variableValue));
}

VariableBool::operator VariableChar() const {
    return VariableChar(this->variableName,
        char(this->variableValue));
}
