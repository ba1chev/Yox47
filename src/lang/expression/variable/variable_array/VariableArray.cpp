#include "src/lang/expression/variable/variable_array/VariableArray.h"


VariableArray::VariableArray(const std::string& variableName,
    const size_t variableIndex): VariableBase(variableName, variableIndex) {}

SemanticArrayBase* VariableArray::evaluate(SemanticCallStack& stack) const {
    // throwing an error if the stored variable is of another type
    return dynamic_cast<SemanticVariable<SemanticArrayBase*>&>(
        stack.getVariable(this->variableIndex)).getValue();
}

void VariableArray::write(std::ostream& os) const {
    os << "[ARRAY][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

ExpressionBase<SemanticArrayBase*>* VariableArray::clone() const {
    return new VariableArray(*this);
}

VariableType VariableArray::getVariableType() const {
    return VariableType::Array;
}
