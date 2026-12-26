#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/statement/StatementBase.h"
#include "src/statement/condition/ConditionType.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class ConditionBase: public StatementBase {
protected:
    ExpressionBase<bool>* condition = nullptr;
    HeterogeneousVector<StatementBase> body;

    void executeStatements(HeterogeneousVector<StatementBase>& statements);

public:
    ConditionBase(ExpressionBase<bool>* condition,
        const HeterogeneousVector<StatementBase>& body);

    StatementType getStatementType() const override;
    virtual ConditionType getConditionType() const = 0;
};
