#include "src/statement/condition/condition_if_else/ConditionIfElse.h"


ConditionIfElse::ConditionIfElse(ExpressionBase<bool>* condition,
    const HeterogeneousVector<StatementBase>& body,
    const HeterogeneousVector<StatementBase>& elseBody):
        ConditionIf(condition, body) {
    this->elseBody = elseBody;
}

StatementResult ConditionIfElse::execute(SemanticCallStack& stack) {
    if (this->condition->evaluate(stack)) {
        return this->executeStatements(this->ifBody, stack);
    }
    return this->executeStatements(this->elseBody, stack);
}

StatementBase* ConditionIfElse::clone() const {
    return new ConditionIfElse(*this);
}

ConditionType ConditionIfElse::getConditionType() const {
    return ConditionType::IfElse;
}
