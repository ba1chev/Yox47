#include "src/statement/condition/ConditionBase.h"


ConditionBase::ConditionBase(const HeterogeneousVector<StatementBase>& body):
    StatementBase() {
    this->ifBody = body;
}

StatementType ConditionBase::getStatementType() const {
    return StatementType::Condition;
}
