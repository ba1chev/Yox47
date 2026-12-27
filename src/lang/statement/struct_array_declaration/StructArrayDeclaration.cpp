#include "src/lang/semantic/semantic_struct_array/SemanticStructArray.h"
#include "src/lang/statement/struct_array_declaration/StructArrayDeclaration.h"


StructArrayDeclaration::StructArrayDeclaration(const size_t size, const size_t structSize,
    const HeterogeneousVector<StatementBase>& elementValues):
        StatementBase() {
    this->size = size;
    this->structSize = structSize;
    this->elementValues = elementValues;
}

StatementResult StructArrayDeclaration::execute(SemanticCallStack& stack) {
    // the stack owns the array before its elements get their values
    stack.pushVariable(new SemanticStructArray(this->size, this->structSize, true));
    for (size_t i = 0; i < this->elementValues.getSize(); i++) {
        this->elementValues[i].execute(stack);
    }
    return StatementResult::Normal;
}

StatementBase* StructArrayDeclaration::clone() const {
    return new StructArrayDeclaration(*this);
}

StatementType StructArrayDeclaration::getStatementType() const {
    return StatementType::StructArrayDeclaration;
}

void StructArrayDeclaration::compile(CodeGenerator& generator) {
    generator.createStructArray(this->size, this->structSize);
    for (size_t i = 0; i < this->elementValues.getSize(); i++) {
        this->elementValues[i].compile(generator);
    }
}
