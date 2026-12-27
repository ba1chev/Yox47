#include <stdexcept>

#include "src/lang/expression/struct_part/StructPart.h"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


StructPart::StructPart(ExpressionBase<StructAddress>* structure, const size_t offset):
    ExpressionBase() {
    if (!structure) {
        throw std::runtime_error("Nullptr detected");
    }
    this->structure = structure;
    this->offset = offset;
}

StructPart::StructPart(ExpressionBase<StructAddress>* structure, const size_t offset,
    ExpressionBase<size_t>* index, const size_t arraySize, const size_t elementSize):
        StructPart(structure, offset) {
    if (!index) {
        throw std::runtime_error("Nullptr detected");
    }
    this->index = index;
    this->arraySize = arraySize;
    this->elementSize = elementSize;
}

StructAddress StructPart::evaluate(SemanticCallStack& stack) const {
    const StructAddress address = this->structure->evaluate(stack) + this->offset;
    if (!this->index) {
        return address;
    }
    const size_t elementIndex = this->index->evaluate(stack);
    SemanticArrayBase::checkIndex(elementIndex, this->arraySize);
    return address + elementIndex * this->elementSize;
}

void StructPart::write(std::ostream& os) const {
    os << *this->structure << "[OFFSET=" << this->offset << "]";
    if (this->index) {
        os << "[" << *this->index << "]";
    }
}

ExpressionBase<StructAddress>* StructPart::clone() const {
    return new StructPart(*this);
}

ExpressionType StructPart::getExpessionType() const {
    return ExpressionType::StructPart;
}

void StructPart::compile(CodeGenerator& generator) const {
    this->structure->compile(generator);
    generator.addOffset(this->offset);
    if (this->index) {
        generator.push();
        this->index->compile(generator);
        generator.pop();
        generator.loadPartElement(this->arraySize, this->elementSize);
    }
}
