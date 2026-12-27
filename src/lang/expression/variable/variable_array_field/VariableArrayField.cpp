#include <stdexcept>

#include "src/lang/expression/variable/variable_array_field/VariableArrayField.h"


VariableArrayField::VariableArrayField(const std::string& variableName,
    const size_t variableIndex, ExpressionBase<StructAddress>* structure,
    const size_t offset, const size_t arraySize):
        VariableBase(variableName, variableIndex) {
    if (!structure) {
        throw std::runtime_error("Nullptr detected");
    }
    this->structure = structure;
    this->offset = offset;
    this->arraySize = arraySize;
}

SemanticArrayBase* VariableArrayField::evaluate(SemanticCallStack& stack) const {
    const StructAddress address = this->structure->evaluate(stack) + this->offset;
    // throwing an error if the stored variable is of another type
    SemanticArrayBase* array = dynamic_cast<SemanticVariable<SemanticArrayBase*>&>(
        stack.getVariable(this->variableIndex)).getValue();
    array->setAddress(address);
    return array;
}

void VariableArrayField::compile(CodeGenerator& generator) const {
    this->structure->compile(generator);
    generator.addOffset(this->offset);
    generator.loadArrayView(this->variableIndex, this->arraySize);
}

void VariableArrayField::write(std::ostream& os) const {
    os << *this->structure << "[OFFSET=" << this->offset << "]";
    os << "[SIZE=" << this->arraySize << "]";
}

ExpressionBase<SemanticArrayBase*>* VariableArrayField::clone() const {
    return new VariableArrayField(*this);
}

VariableType VariableArrayField::getVariableType() const {
    return VariableType::ArrayField;
}
