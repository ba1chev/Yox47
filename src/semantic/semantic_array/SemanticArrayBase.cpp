#include <stdexcept>

#include "src/semantic/semantic_array/SemanticArrayBase.h"


SemanticArrayBase::SemanticArrayBase():
    SemanticVariable(this) {}

std::string SemanticArrayBase::getText() const {
    throw std::runtime_error("Only an array of char_t can be used as a text");
}

void SemanticArrayBase::write(std::ostream& os) const {
    os << this->getText();
}

SemanticVariableBase* SemanticArrayBase::clone() const {
    throw std::runtime_error("An array cannot be copied");
}
