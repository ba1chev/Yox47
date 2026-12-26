#pragma once

#include "src/statement/condition/ConditionBase.h"


class ConditionIf: public ConditionBase {
public:
    ConditionIf(ExpressionBase<bool>* condition,
        const HeterogeneousVector<StatementBase>& body);

    void execute() override;
    StatementBase* clone() const override;
    ConditionType getConditionType() const override;
};
