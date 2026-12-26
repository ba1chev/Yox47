#pragma once

#include "src/statement/condition/ConditionBase.h"


class ConditionIfElse: public ConditionBase {
protected:
    HeterogeneousVector<StatementBase> elseBody;

public:
    ConditionIfElse(ExpressionBase<bool>* condition,
        const HeterogeneousVector<StatementBase>& body,
        const HeterogeneousVector<StatementBase>& elseBody);

    void execute() override;
    StatementBase* clone() const override;
    ConditionType getConditionType() const override;
};
