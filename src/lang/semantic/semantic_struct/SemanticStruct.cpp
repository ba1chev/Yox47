#include <stdexcept>

#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"


SemanticStruct::SemanticStruct(const size_t size):
    SemanticVariable(new char[size]()) {}

SemanticStruct::~SemanticStruct() {
    delete[] this->getValue();
}

void SemanticStruct::write(std::ostream& os) const {
    throw std::runtime_error("A structure cannot be printed");
}

SemanticVariableBase* SemanticStruct::clone() const {
    throw std::runtime_error("A structure must be copied with StructCopy");
}
