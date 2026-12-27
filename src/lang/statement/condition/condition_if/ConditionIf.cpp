#include <stdexcept>

#include "src/lang/statement/condition/condition_if/ConditionIf.h"


ConditionIf::ConditionIf(ExpressionBase<bool>* condition,
    const HeterogeneousVector<StatementBase>& body):
        ConditionBase(body) {
    if (!condition) {
        throw std::runtime_error("Nullptr detected");
    }
    this->condition = condition;
}

StatementResult ConditionIf::execute(SemanticCallStack& stack) {
    if (this->condition->evaluate(stack)) {
        // passing the result up because a break
        // inside the body is for the outer loop
        return this->executeStatements(this->ifBody, stack);
    }
    return StatementResult::Normal;
}

StatementBase* ConditionIf::clone() const {
    return new ConditionIf(*this);
}

ConditionType ConditionIf::getConditionType() const {
    return ConditionType::If;
}

void ConditionIf::compile(CodeGenerator& generator) {
    const std::string endLabel = generator.createLabel();
    this->condition->compile(generator);
    generator.jumpIfFalse(endLabel);
    this->compileStatements(this->ifBody, generator);
    generator.placeLabel(endLabel);
}
