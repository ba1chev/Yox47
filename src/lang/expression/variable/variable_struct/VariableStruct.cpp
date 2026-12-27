#include "src/lang/expression/variable/variable_struct/VariableStruct.h"


VariableStruct::VariableStruct(const std::string& variableName,
    const size_t variableIndex): VariableBase(variableName, variableIndex) {}

StructAddress VariableStruct::evaluate(SemanticCallStack& stack) const {
    // throwing an error if the stored variable is of another type
    return dynamic_cast<SemanticVariable<StructAddress>&>(
        stack.getVariable(this->variableIndex)).getValue();
}

void VariableStruct::write(std::ostream& os) const {
    os << "[STRUCT][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

ExpressionBase<StructAddress>* VariableStruct::clone() const {
    return new VariableStruct(*this);
}

VariableType VariableStruct::getVariableType() const {
    return VariableType::Struct;
}
