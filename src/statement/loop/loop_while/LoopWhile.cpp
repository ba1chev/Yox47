#include "src/statement/loop/loop_while/LoopWhile.h"


LoopWhile::LoopWhile(ExpressionBase<bool>* conditionExpression,
    const HeterogeneousVector<StatementBase>& loopBody):
        LoopBase(conditionExpression, loopBody) {}

StatementResult LoopWhile::execute(SemanticCallStack& stack) {
    while (this->conditionExpression->evaluate(stack)) {
        const StatementResult result = this->executeStatements(this->loopBody, stack);
        // a continue needs no handling because the
        // rest of the body is already skipped
        if (result == StatementResult::Break) {
            break;
        }
        if (result == StatementResult::Return) {
            return result;
        }
    }
    return StatementResult::Normal;
}

StatementBase* LoopWhile::clone() const {
    return new LoopWhile(*this);
}

LoopType LoopWhile::getLoopType() const {
    return LoopType::While;
}
