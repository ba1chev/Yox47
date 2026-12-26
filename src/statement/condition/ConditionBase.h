#pragma once

#include "src/statement/StatementBase.h"
#include "src/statement/condition/ConditionType.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class ConditionBase: public StatementBase {
protected:
    HeterogeneousVector<StatementBase> body;

    StatementResult executeStatements(HeterogeneousVector<StatementBase>& statements);

public:
    ConditionBase(const HeterogeneousVector<StatementBase>& body);

    StatementType getStatementType() const override;
    virtual ConditionType getConditionType() const = 0;
};
