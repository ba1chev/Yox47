#include <stdexcept>

#include "src/statement/condition/condition_if/ConditionIf.h"


ConditionIf::ConditionIf(ExpressionBase<bool>* condition,
    const HeterogeneousVector<StatementBase>& body):
        ConditionBase(body) {
    if (!condition) {
        throw std::runtime_error("Nullptr detected");
    }
    this->condition = condition;
}

StatementResult ConditionIf::execute() {
    if (this->condition->evaluate()) {
        // passing the result up because a break
        // inside the body is for the outer loop
        return this->executeStatements(this->ifBody);
    }
    return StatementResult::Normal;
}

StatementBase* ConditionIf::clone() const {
    return new ConditionIf(*this);
}

ConditionType ConditionIf::getConditionType() const {
    return ConditionType::If;
}
