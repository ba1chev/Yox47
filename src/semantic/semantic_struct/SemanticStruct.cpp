#include "src/semantic/semantic_struct/SemanticStruct.hpp"


SemanticStruct::SemanticStruct(const size_t size):
    SemanticVariable(this) {
    if (size == 0) {
        throw std::runtime_error("A structure must have at least one field");
    }
    this->bytes = new char[size]();
    this->size = size;
}

SemanticStruct::~SemanticStruct() {
    delete[] this->bytes;
}

void SemanticStruct::checkField(const size_t offset, const size_t fieldSize) const {
    if (fieldSize > this->size || offset > this->size - fieldSize) {
        throw std::runtime_error("The field is outside of the structure");
    }
}

void SemanticStruct::copyFields(const SemanticStruct& other) {
    if (this->size != other.size) {
        throw std::runtime_error("The structures have different sizes");
    }
    // a = a is allowed too
    std::memmove(this->bytes, other.bytes, this->size);
}

size_t SemanticStruct::getSize() const {
    return this->size;
}

void SemanticStruct::write(std::ostream& os) const {
    throw std::runtime_error("A structure cannot be printed");
}

SemanticVariableBase* SemanticStruct::clone() const {
    throw std::runtime_error("A structure must be copied with copyFields");
}
