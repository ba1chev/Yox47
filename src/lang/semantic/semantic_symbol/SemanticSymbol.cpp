#include "src/lang/semantic/semantic_symbol/SemanticSymbol.h"


SemanticSymbol::SemanticSymbol(const std::string& name, const ParsedExpressionType type,
    const bool isConstant, const size_t index,
    const ParsedStruct* structure, const size_t arraySize) {
    this->name = name;
    this->type = type;
    this->isConstant = isConstant;
    this->index = index;
    this->structure = structure;
    this->arraySize = arraySize;
}

const std::string& SemanticSymbol::getName() const {
    return this->name;
}

ParsedExpressionType SemanticSymbol::getType() const {
    return this->type;
}

bool SemanticSymbol::getIsConstant() const {
    return this->isConstant;
}

size_t SemanticSymbol::getIndex() const {
    return this->index;
}

const ParsedStruct* SemanticSymbol::getStructure() const {
    return this->structure;
}

size_t SemanticSymbol::getArraySize() const {
    return this->arraySize;
}
