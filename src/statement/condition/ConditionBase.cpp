#include <stdexcept>

#include "src/statement/condition/ConditionBase.h"


ConditionBase::ConditionBase(ExpressionBase<bool>* condition,
    const HeterogeneousVector<StatementBase>& body):
        StatementBase() {
    if (!condition) {
        throw std::runtime_error("Nullptr detected");
    }
    this->body = body;
    this->condition = condition;
}

void ConditionBase::executeStatements(HeterogeneousVector<StatementBase>& statements) {
    for (size_t i = 0; i < statements.getSize(); i++) {
        statements[i].execute();
    }
}

StatementType ConditionBase::getStatementType() const {
    return StatementType::Condition;
}
