#pragma once

#include "src/statement/loop/LoopBase.h"


class LoopWhile: public LoopBase {
public:
    LoopWhile(ExpressionBase<bool>* conditionExpression,
        const HeterogeneousVector<StatementBase>& loopBody);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    LoopType getLoopType() const override;
};
