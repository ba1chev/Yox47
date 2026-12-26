#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/statement/StatementBase.h"
#include "src/statement/loop/LoopType.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class LoopBase: public StatementBase {
protected:
    ExpressionBase<bool>* conditionExpression = nullptr;
    HeterogeneousVector<StatementBase> loopBody;

public:
    LoopBase(ExpressionBase<bool>* conditionExpression,
        const HeterogeneousVector<StatementBase>& loopBody);

    StatementType getStatementType() const override;
    virtual LoopType getLoopType() const = 0;
};