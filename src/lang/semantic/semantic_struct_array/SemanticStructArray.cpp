#include <stdexcept>

#include "src/lang/semantic/semantic_struct_array/SemanticStructArray.h"


SemanticStructArray::SemanticStructArray(const size_t size, const size_t structSize,
    const bool isOwner): SemanticArrayBase() {
    if (size == 0) {
        throw std::runtime_error("An array must have at least one element");
    }
    if (isOwner) {
        this->structures = new char[size * structSize]();
    }
    this->size = size;
    this->structSize = structSize;
    this->isOwner = isOwner;
}

SemanticStructArray::~SemanticStructArray() {
    if (this->isOwner) {
        delete[] this->structures;
    }
}

StructAddress SemanticStructArray::getElement(const size_t index) const {
    checkIndex(index, this->size);
    return this->structures + index * this->structSize;
}

size_t SemanticStructArray::getSize() const {
    return this->size;
}

void SemanticStructArray::setAddress(char* address) {
    if (this->isOwner) {
        throw std::runtime_error("The array has its own elements");
    }
    this->structures = address;
}
