#include "src/expression/variable/VariableBase.h"


VariableBase::VariableBase(const std::string& variableName):
    ExpressionBase() {
    this->variableName = variableName;
}

ExpressionType VariableBase::getExpessionType() const {
    return ExpressionType::Varibale;
}

const std::string VariableBase::getVariableName() const {
    return this->variableName;
}