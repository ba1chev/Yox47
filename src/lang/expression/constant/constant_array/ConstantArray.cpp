#include "src/lang/semantic/semantic_array/SemanticArray.hpp"
#include "src/lang/expression/constant/constant_array/ConstantArray.h"


static SemanticArrayBase* createArray(const std::string& text) {
    // an empty text is only one zero, because
    // an array must have at least one element
    size_t size = text.size();
    if (size == 0) {
        size = 1;
    }
    SemanticArray<char>* array = new SemanticArray<char>(size);
    for (size_t i = 0; i < text.size(); i++) {
        array->setElement(i, text[i]);
    }
    return array;
}


ConstantArray::ConstantArray(const std::string& text):
    ConstantBase(createArray(text)) {}

ConstantArray::~ConstantArray() {
    delete this->constantValue;
}

SemanticArrayBase* ConstantArray::evaluate(SemanticCallStack& stack) const {
    return this->constantValue;
}

void ConstantArray::write(std::ostream& os) const {
    os << "[CONST_ARRAY][VALUE=" << *this->constantValue << "]";
}

std::string ConstantArray::getWholeText() const {
    const SemanticArray<char>& array =
        dynamic_cast<const SemanticArray<char>&>(*this->constantValue);
    std::string text = "";
    for (size_t i = 0; i < array.getSize(); i++) {
        text += array.getElement(i);
    }
    return text;
}

ExpressionBase<SemanticArrayBase*>* ConstantArray::clone() const {
    return new ConstantArray(this->getWholeText());
}

void ConstantArray::compile(CodeGenerator& generator) const {
    generator.loadText(this->getWholeText());
}

ConstantType ConstantArray::getConstantType() const {
    return ConstantType::Array;
}
