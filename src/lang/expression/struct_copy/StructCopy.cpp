#include <cstring>
#include <stdexcept>

#include "src/lang/expression/struct_copy/StructCopy.h"


StructCopy::StructCopy(ExpressionBase<StructAddress>* destination,
    ExpressionBase<StructAddress>* source, const size_t size):
        ExpressionBase() {
    if (!destination || !source) {
        throw std::runtime_error("Nullptr detected");
    }
    this->destination = destination;
    this->source = source;
    this->size = size;
}

StructAddress StructCopy::evaluate(SemanticCallStack& stack) const {
    const StructAddress oldStruct = this->source->evaluate(stack);
    const StructAddress newStruct = this->destination->evaluate(stack);
    // a = a is allowed too
    std::memmove(newStruct, oldStruct, this->size);
    return newStruct;
}

void StructCopy::write(std::ostream& os) const {
    os << "(" << *this->destination << " = " << *this->source << ")";
}

ExpressionBase<StructAddress>* StructCopy::clone() const {
    return new StructCopy(*this);
}

ExpressionType StructCopy::getExpessionType() const {
    return ExpressionType::StructCopy;
}

void StructCopy::compile(CodeGenerator& generator) const {
    this->source->compile(generator);
    generator.push();
    this->destination->compile(generator);
    generator.pop();
    generator.copyStruct(this->size);
}
