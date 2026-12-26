#include "src/statement/condition/condition_if_else/ConditionIfElse.h"


ConditionIfElse::ConditionIfElse(ExpressionBase<bool>* condition,
    const HeterogeneousVector<StatementBase>& body,
    const HeterogeneousVector<StatementBase>& elseBody):
        ConditionBase(condition, body) {
    this->elseBody = elseBody;
}

void ConditionIfElse::execute() {
    if (this->condition->evaluate()) {
        this->executeStatements(this->body);
    } else {
        this->executeStatements(this->elseBody);
    }
}

StatementBase* ConditionIfElse::clone() const {
    return new ConditionIfElse(*this);
}

ConditionType ConditionIfElse::getConditionType() const {
    return ConditionType::IfElse;
}
