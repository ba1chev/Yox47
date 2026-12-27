#pragma once

#include "src/statement/loop/LoopBase.h"
#include "src/statement/assignment/Assignment.hpp"


template <class T>
class LoopFor: public LoopBase {
private:
    Assignment<T> startAssignment;
    Assignment<T> iterativeAssignment;

public:
    LoopFor(const Assignment<T>& startAssignment,
        ExpressionBase<bool>* conditionExpression,
        const Assignment<T>& iterativeAssignment,
        const HeterogeneousVector<StatementBase>& loopBody);

    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    LoopType getLoopType() const override;
};

template <class T>
LoopFor<T>::LoopFor(const Assignment<T>& startAssignment,
    ExpressionBase<bool>* conditionExpression,
    const Assignment<T>& iterativeAssignment,
    const HeterogeneousVector<StatementBase>& loopBody):
        LoopBase(conditionExpression, loopBody),
        startAssignment(startAssignment),
        iterativeAssignment(iterativeAssignment) {}

template <class T>
StatementResult LoopFor<T>::execute(SemanticCallStack& stack) {
    const size_t variablesCount = stack.getVariablesCount();
    StatementResult loopResult = StatementResult::Normal;
    // the iterative assignment is executed after a continue as well
    for (this->startAssignment.execute(stack);
        this->conditionExpression->evaluate(stack);
        this->iterativeAssignment.execute(stack)) {
        const StatementResult result = this->executeStatements(this->loopBody, stack);
        if (result == StatementResult::Break) {
            break;
        }
        if (result == StatementResult::Return) {
            loopResult = result;
            break;
        }
    }
    // a variable declared by the start assignment dies with the loop
    stack.popVariablesTo(variablesCount);
    return loopResult;
}

template <class T>
StatementBase* LoopFor<T>::clone() const {
    return new LoopFor<T>(*this);
}

template <class T>
LoopType LoopFor<T>::getLoopType() const {
    return LoopType::For;
}
