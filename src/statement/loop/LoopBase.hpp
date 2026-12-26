#pragma once

#include <stdexcept>

#include "src/expression/ExpressionBase.hpp"
#include "src/statement/StatementBase.h"
#include "src/statement/loop/LoopType.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


template <class T>
class LoopBase: public StatementBase {
protected:
    ExpressionBase<T>* conditionExpression = nullptr;
    HeterogeneousVector<StatementBase> loopBody;

public:
    LoopBase(ExpressionBase<T>* conditionExpression,
        const HeterogeneousVector<StatementBase>& loopBody);

    StatementType getStatementType() const override;
    virtual LoopType getLoopType() const = 0;
};

template <class T>
LoopBase<T>::LoopBase(ExpressionBase<T>* conditionExpression,
    const HeterogeneousVector<StatementBase>& loopBody):
        StatementBase() {
    if (!conditionExpression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->conditionExpression = conditionExpression;
    this->loopBody = loopBody;
}

template <class T>
StatementType LoopBase<T>::getStatementType() const {
    return StatementType::Loop;
}
