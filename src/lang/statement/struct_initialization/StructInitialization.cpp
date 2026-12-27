#include <stdexcept>

#include "src/lang/statement/struct_initialization/StructInitialization.h"


StructInitialization::StructInitialization(ExpressionBase<StructAddress>* firstStruct,
    VariableBase<StructAddress>* current, VariableBase<StructAddress>* end,
    const size_t count, const size_t structSize, const bool isDeclaration,
    const HeterogeneousVector<StatementBase>& fieldValues):
        StatementBase() {
    if (!firstStruct || !current || !end) {
        throw std::runtime_error("Nullptr detected");
    }
    if (count == 0) {
        throw std::runtime_error("There must be at least one structure");
    }
    this->firstStruct = firstStruct;
    this->current = current;
    this->end = end;
    this->count = count;
    this->structSize = structSize;
    this->isDeclaration = isDeclaration;
    this->fieldValues = fieldValues;
}

StatementResult StructInitialization::execute(SemanticCallStack& stack) {
    const size_t variablesCount = stack.getVariablesCount();
    const StructAddress first = this->firstStruct->evaluate(stack);
    const StructAddress last = first + this->count * this->structSize;
    if (this->isDeclaration) {
        stack.pushVariable(SemanticVariable<StructAddress>(first));
        stack.pushVariable(SemanticVariable<StructAddress>(last));
    } else {
        this->end->setVariableValue(stack, last);
    }
    for (size_t i = 0; i < this->count; i++) {
        this->current->setVariableValue(stack, first + i * this->structSize);
        for (size_t j = 0; j < this->fieldValues.getSize(); j++) {
            this->fieldValues[j].execute(stack);
        }
    }
    stack.popVariablesTo(variablesCount);
    return StatementResult::Normal;
}

StatementBase* StructInitialization::clone() const {
    return new StructInitialization(*this);
}

StatementType StructInitialization::getStatementType() const {
    return StatementType::StructInitialization;
}

void StructInitialization::compile(CodeGenerator& generator) {
    const std::string startLabel = generator.createLabel();
    generator.enterBlock();
    this->firstStruct->compile(generator);
    if (this->isDeclaration) {
        generator.declareVariable();
        generator.addOffset(this->count * this->structSize);
        generator.declareVariable();
    } else {
        this->current->compileAssignment(generator);
        this->firstStruct->compile(generator);
        generator.addOffset(this->count * this->structSize);
        this->end->compileAssignment(generator);
    }

    generator.placeLabel(startLabel);
    for (size_t i = 0; i < this->fieldValues.getSize(); i++) {
        this->fieldValues[i].compile(generator);
    }
    // going to the next structure until the end
    this->end->compile(generator);
    generator.push();
    this->current->compile(generator);
    generator.addOffset(this->structSize);
    this->current->compileAssignment(generator);
    generator.pop();
    generator.jumpIfDifferent(startLabel);
    generator.leaveBlock();
}
