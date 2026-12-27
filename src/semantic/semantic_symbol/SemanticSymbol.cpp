#include "src/semantic/semantic_symbol/SemanticSymbol.h"


SemanticSymbol::SemanticSymbol(const std::string& name, const ParsedExpressionType type,
    const bool isConstant, const size_t index) {
    this->name = name;
    this->type = type;
    this->isConstant = isConstant;
    this->index = index;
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
