#include <cstring>
#include <stdexcept>

#include "src/lang/expression/struct_value/StructValue.h"


StructValue::StructValue(ExpressionBase<StructAddress>* structure, const size_t size,
    const HeterogeneousVector<StatementBase>& fieldValues):
        ExpressionBase() {
    if (!structure) {
        throw std::runtime_error("Nullptr detected");
    }
    this->structure = structure;
    this->size = size;
    this->fieldValues = fieldValues;
}

StructAddress StructValue::evaluate(SemanticCallStack& stack) const {
    const StructAddress address = this->structure->evaluate(stack);
    // the old values can still be there if this is in a loop
    std::memset(address, 0, this->size);
    for (size_t i = 0; i < this->fieldValues.getSize(); i++) {
        this->fieldValues[i].execute(stack);
    }
    return address;
}

void StructValue::write(std::ostream& os) const {
    os << *this->structure << "{" << this->fieldValues.getSize() << " values}";
}

ExpressionBase<StructAddress>* StructValue::clone() const {
    return new StructValue(*this);
}

ExpressionType StructValue::getExpessionType() const {
    return ExpressionType::StructValue;
}

void StructValue::compile(CodeGenerator& generator) const {
    this->structure->compile(generator);
    generator.clearStruct(this->size);
    for (size_t i = 0; i < this->fieldValues.getSize(); i++) {
        this->fieldValues[i].compile(generator);
    }
    this->structure->compile(generator);
}
