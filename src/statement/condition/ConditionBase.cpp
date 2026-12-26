#include "src/statement/condition/ConditionBase.h"


ConditionBase::ConditionBase(const HeterogeneousVector<StatementBase>& body):
    StatementBase() {
    this->body = body;
}

StatementResult ConditionBase::executeStatements(HeterogeneousVector<StatementBase>& statements) {
    for (size_t i = 0; i < statements.getSize(); i++) {
        const StatementResult result = statements[i].execute();
        // stopping early so the result reaches the statement that handles it
        if (result != StatementResult::Normal) {
            return result;
        }
    }
    return StatementResult::Normal;
}

StatementType ConditionBase::getStatementType() const {
    return StatementType::Condition;
}
