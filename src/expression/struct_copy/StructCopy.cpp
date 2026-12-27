#include <stdexcept>

#include "src/expression/struct_copy/StructCopy.h"


StructCopy::StructCopy(ExpressionBase<SemanticStruct*>* destination,
    ExpressionBase<SemanticStruct*>* source, const size_t size):
        ExpressionBase() {
    if (!destination || !source) {
        throw std::runtime_error("Nullptr detected");
    }
    this->destination = destination;
    this->source = source;
    this->size = size;
}

SemanticStruct* StructCopy::evaluate(SemanticCallStack& stack) const {
    const SemanticStruct* oldStruct = this->source->evaluate(stack);
    SemanticStruct* newStruct = this->destination->evaluate(stack);
    newStruct->copyFields(*oldStruct);
    return newStruct;
}

void StructCopy::write(std::ostream& os) const {
    os << "(" << *this->destination << " = " << *this->source << ")";
}

ExpressionBase<SemanticStruct*>* StructCopy::clone() const {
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
