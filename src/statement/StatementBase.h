#pragma once

#include "src/statement/StatementType.h"
#include "src/statement/StatementResult.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class StatementBase {
protected:
    // executing the statements one by one until
    // one of them does not finish normally
    StatementResult executeStatements(HeterogeneousVector<StatementBase>& statements);

public:
    virtual StatementResult execute() = 0;
    virtual StatementType getStatementType() const = 0;
    virtual StatementBase* clone() const = 0;
    virtual ~StatementBase() = default;
};