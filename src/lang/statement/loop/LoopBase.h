#pragma once

#include "src/lang/statement/StatementBase.h"
#include "src/lang/statement/loop/LoopType.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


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