#include "src/statement/condition/condition_if/ConditionIf.h"


ConditionIf::ConditionIf(ExpressionBase<bool>* condition,
    const HeterogeneousVector<StatementBase>& body):
        ConditionBase(condition, body) {}

void ConditionIf::execute() {
    if (this->condition->evaluate()) {
        this->executeStatements(this->body);
    }
}

StatementBase* ConditionIf::clone() const {
    return new ConditionIf(*this);
}

ConditionType ConditionIf::getConditionType() const {
    return ConditionType::If;
}
