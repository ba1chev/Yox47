#pragma once

#include "src/lang/statement/loop/LoopBase.h"


class LoopFor: public LoopBase {
private:
    // vectors because they own and clone their
    // statements, usually each one holds one assignment
    HeterogeneousVector<StatementBase> startStatements;
    HeterogeneousVector<StatementBase> iterativeStatements;

public:
    LoopFor(const HeterogeneousVector<StatementBase>& startStatements,
        ExpressionBase<bool>* conditionExpression,
        const HeterogeneousVector<StatementBase>& iterativeStatements,
        const HeterogeneousVector<StatementBase>& loopBody);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    LoopType getLoopType() const override;
};
