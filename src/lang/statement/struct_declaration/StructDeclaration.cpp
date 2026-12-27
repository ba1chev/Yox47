#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/statement/struct_declaration/StructDeclaration.h"


StructDeclaration::StructDeclaration(const size_t size,
    const HeterogeneousVector<StatementBase>& fieldValues):
        StatementBase() {
    this->size = size;
    this->fieldValues = fieldValues;
}

StatementResult StructDeclaration::execute(SemanticCallStack& stack) {
    // the stack owns the structure before its fields get their values
    stack.pushVariable(new SemanticStruct(this->size));
    for (size_t i = 0; i < this->fieldValues.getSize(); i++) {
        this->fieldValues[i].execute(stack);
    }
    return StatementResult::Normal;
}

StatementBase* StructDeclaration::clone() const {
    return new StructDeclaration(*this);
}

StatementType StructDeclaration::getStatementType() const {
    return StatementType::StructDeclaration;
}

void StructDeclaration::compile(CodeGenerator& generator) {
    generator.createStruct(this->size);
    for (size_t i = 0; i < this->fieldValues.getSize(); i++) {
        this->fieldValues[i].compile(generator);
    }
}
