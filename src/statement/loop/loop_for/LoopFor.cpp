#include "src/statement/loop/loop_for/LoopFor.h"


LoopFor::LoopFor(const HeterogeneousVector<StatementBase>& startStatements,
    ExpressionBase<bool>* conditionExpression,
    const HeterogeneousVector<StatementBase>& iterativeStatements,
    const HeterogeneousVector<StatementBase>& loopBody):
        LoopBase(conditionExpression, loopBody),
        startStatements(startStatements),
        iterativeStatements(iterativeStatements) {}

StatementResult LoopFor::execute(SemanticCallStack& stack) {
    const size_t variablesCount = stack.getVariablesCount();
    // not using executeStatements because the declared
    // variable has to live until the end of the loop
    for (size_t i = 0; i < this->startStatements.getSize(); i++) {
        this->startStatements[i].execute(stack);
    }

    StatementResult loopResult = StatementResult::Normal;
    while (this->conditionExpression->evaluate(stack)) {
        const StatementResult result = this->executeStatements(this->loopBody, stack);
        if (result == StatementResult::Break) {
            break;
        }
        if (result == StatementResult::Return) {
            loopResult = result;
            break;
        }
        // executed after a continue as well
        this->executeStatements(this->iterativeStatements, stack);
    }
    // a variable declared by the start statements dies with the loop
    stack.popVariablesTo(variablesCount);
    return loopResult;
}

StatementBase* LoopFor::clone() const {
    return new LoopFor(*this);
}

LoopType LoopFor::getLoopType() const {
    return LoopType::For;
}
