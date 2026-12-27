#include <stdexcept>

#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


SemanticArrayBase::SemanticArrayBase():
    SemanticVariable(this) {}

void SemanticArrayBase::checkIndex(const size_t index, const size_t size) {
    if (index >= size) {
        throw std::runtime_error("The index is outside of the array with size " +
            std::to_string(size));
    }
}

std::string SemanticArrayBase::getText() const {
    throw std::runtime_error("Only an array of char_t can be used as a text");
}

void SemanticArrayBase::write(std::ostream& os) const {
    os << this->getText();
}

SemanticVariableBase* SemanticArrayBase::clone() const {
    throw std::runtime_error("An array cannot be copied");
}
