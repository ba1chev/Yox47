#pragma once

#include "src/lang/statement/condition/condition_if/ConditionIf.h"


class ConditionIfElse: public ConditionIf {
protected:
    // else if is made by placing
    // another condition in this body
    HeterogeneousVector<StatementBase> elseBody;

public:
    ConditionIfElse(ExpressionBase<bool>* condition,
        const HeterogeneousVector<StatementBase>& body,
        const HeterogeneousVector<StatementBase>& elseBody);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    ConditionType getConditionType() const override;
};
