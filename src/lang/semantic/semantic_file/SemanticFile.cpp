#include <stdexcept>

#include "src/lang/semantic/semantic_file/SemanticFile.h"


SemanticFile::SemanticFile(const StreamBase* file):
    SemanticVariable(file) {
    if (!file) {
        throw std::runtime_error("Nullptr detected");
    }
}

SemanticFile::~SemanticFile() {
    delete this->getValue();
}

SemanticVariableBase* SemanticFile::clone() const {
    throw std::runtime_error("An opened file cannot be copied");
}
