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

StatementType ConditionBase::getStatementType() const {
    return StatementType::Condition;
}
