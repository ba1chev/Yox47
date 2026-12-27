#pragma once

#include "src/statement/StatementBase.h"
#include "src/statement/condition/ConditionType.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class ConditionBase: public StatementBase {
protected:
    // used as a default body in the switch
    HeterogeneousVector<StatementBase> ifBody;

public:
    ConditionBase(const HeterogeneousVector<StatementBase>& body);

    StatementType getStatementType() const override;
    virtual ConditionType getConditionType() const = 0;
};
