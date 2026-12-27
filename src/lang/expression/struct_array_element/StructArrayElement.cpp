#include <stdexcept>

#include "src/lang/semantic/semantic_struct_array/SemanticStructArray.h"
#include "src/lang/expression/struct_array_element/StructArrayElement.h"


StructArrayElement::StructArrayElement(ExpressionBase<SemanticArrayBase*>* array,
    ExpressionBase<size_t>* index, const size_t structSize):
        ExpressionBase() {
    if (!array || !index) {
        throw std::runtime_error("Nullptr detected");
    }
    this->array = array;
    this->index = index;
    this->structSize = structSize;
}

StructAddress StructArrayElement::evaluate(SemanticCallStack& stack) const {
    // throwing an error if the array is of another type
    const SemanticStructArray& structures =
        dynamic_cast<const SemanticStructArray&>(*this->array->evaluate(stack));
    return structures.getElement(this->index->evaluate(stack));
}

void StructArrayElement::write(std::ostream& os) const {
    os << *this->array << "[" << *this->index << "]";
}

ExpressionBase<StructAddress>* StructArrayElement::clone() const {
    return new StructArrayElement(*this);
}

ExpressionType StructArrayElement::getExpessionType() const {
    return ExpressionType::StructArrayElement;
}

void StructArrayElement::compile(CodeGenerator& generator) const {
    this->array->compile(generator);
    generator.push();
    this->index->compile(generator);
    generator.pop();
    generator.loadStructElement(this->structSize);
}
