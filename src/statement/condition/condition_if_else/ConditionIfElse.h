#pragma once

#include "src/statement/condition/condition_if/ConditionIf.h"


class ConditionIfElse: public ConditionIf {
protected:
    HeterogeneousVector<StatementBase> elseBody;

public:
    ConditionIfElse(ExpressionBase<bool>* condition,
        const HeterogeneousVector<StatementBase>& body,
        const HeterogeneousVector<StatementBase>& elseBody);

    StatementResult execute() override;
    StatementBase* clone() const override;
    ConditionType getConditionType() const override;
};
