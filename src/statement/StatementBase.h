#pragma once

#include "src/statement/StatementResult.h"
#include "src/statement/StatementType.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class StatementBase {
protected:
    StatementResult executeStatements(HeterogeneousVector<StatementBase>& statements);

public:
    virtual StatementResult execute() = 0;
    virtual StatementType getStatementType() const = 0;
    virtual StatementBase* clone() const = 0;
    virtual ~StatementBase() = default;
};