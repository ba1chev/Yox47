#pragma once

#include "src/statement/StatementBase.h"
#include "src/statement/loop/LoopType.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class LoopBase: public StatementBase {
protected:
    // the condition is not owned by the loop
    ExpressionBase<bool>* conditionExpression = nullptr;
    HeterogeneousVector<StatementBase> loopBody;

public:
    LoopBase(ExpressionBase<bool>* conditionExpression,
        const HeterogeneousVector<StatementBase>& loopBody);

    StatementType getStatementType() const override;
    virtual LoopType getLoopType() const = 0;
};