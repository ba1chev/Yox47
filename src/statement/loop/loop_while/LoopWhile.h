#pragma once

#include "src/statement/loop/LoopBase.h"


class LoopWhile: public LoopBase {
public:
    LoopWhile(ExpressionBase<bool>* conditionExpression,
        const HeterogeneousVector<StatementBase>& loopBody);

    StatementResult execute() override;
    StatementBase* clone() const override;
    LoopType getLoopType() const override;
};
