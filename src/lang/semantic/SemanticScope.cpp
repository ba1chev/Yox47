#include <stdexcept>

#include "src/lang/semantic/SemanticScope.h"


void SemanticScope::enterBlock() {
    this->blockStarts.push_back(this->symbols.size());
}

void SemanticScope::leaveBlock() {
    if (this->blockStarts.empty()) {
        throw std::runtime_error("There is no open block");
    }
    while (this->symbols.size() > this->blockStarts.back()) {
        this->symbols.pop_back();
    }
    this->blockStarts.pop_back();
}

void SemanticScope::declare(const std::string& name, const ParsedExpressionType type,
    const bool isConstant, const ParsedStruct* structure, const size_t arraySize) {
    if (this->isDeclaredInBlock(name)) {
        throw std::runtime_error("The name '" + name + "' is already declared");
    }
    this->symbols.push_back(SemanticSymbol(name, type,
        isConstant, this->symbols.size(), structure, arraySize));
}

bool SemanticScope::isDeclaredInBlock(const std::string& name) const {
    size_t blockStart = 0;
    if (!this->blockStarts.empty()) {
        blockStart = this->blockStarts.back();
    }
    const SemanticSymbol* symbol = this->find(name);
    return symbol && symbol->getIndex() >= blockStart;
}

const SemanticSymbol* SemanticScope::find(const std::string& name) const {
    // going backwards so the innermost block is first
    for (size_t i = this->symbols.size(); i > 0; i--) {
        if (this->symbols[i - 1].getName() == name) {
            return &this->symbols[i - 1];
        }
    }
    return nullptr;
}
