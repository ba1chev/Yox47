#include <stdexcept>

#include "src/lang/statement/loop/LoopBase.h"


LoopBase::LoopBase(ExpressionBase<bool>* conditionExpression,
    const HeterogeneousVector<StatementBase>& loopBody):
        StatementBase() {
    if (!conditionExpression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->conditionExpression = conditionExpression;
    this->loopBody = loopBody;
}

StatementType LoopBase::getStatementType() const {
    return StatementType::Loop;
}
