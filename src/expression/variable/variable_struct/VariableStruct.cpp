#include "src/expression/variable/variable_struct/VariableStruct.h"


VariableStruct::VariableStruct(const std::string& variableName,
    const size_t variableIndex): VariableBase(variableName, variableIndex) {}

SemanticStruct* VariableStruct::evaluate(SemanticCallStack& stack) const {
    // throwing an error if the stored variable is of another type
    return dynamic_cast<SemanticVariable<SemanticStruct*>&>(
        stack.getVariable(this->variableIndex)).getValue();
}

void VariableStruct::write(std::ostream& os) const {
    os << "[STRUCT][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

ExpressionBase<SemanticStruct*>* VariableStruct::clone() const {
    return new VariableStruct(*this);
}

VariableType VariableStruct::getVariableType() const {
    return VariableType::Struct;
}
