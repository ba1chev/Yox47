#include "src/statement/condition/condition_if_else/ConditionIfElse.h"


ConditionIfElse::ConditionIfElse(ExpressionBase<bool>* condition,
    const HeterogeneousVector<StatementBase>& body,
    const HeterogeneousVector<StatementBase>& elseBody):
        ConditionIf(condition, body) {
    this->elseBody = elseBody;
}

StatementResult ConditionIfElse::execute() {
    if (this->condition->evaluate()) {
        return this->executeStatements(this->ifBody);
    }
    return this->executeStatements(this->elseBody);
}

StatementBase* ConditionIfElse::clone() const {
    return new ConditionIfElse(*this);
}

ConditionType ConditionIfElse::getConditionType() const {
    return ConditionType::IfElse;
}
