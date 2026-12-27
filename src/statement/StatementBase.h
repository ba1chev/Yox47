#pragma once

#include "src/statement/StatementType.h"
#include "src/statement/StatementResult.h"
#include "src/semantic/SemanticCallStack.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class StatementBase {
protected:
    // executing the statements one by one until
    // one of them does not finish normally
    // the variables declared by them die at the end
    StatementResult executeStatements(HeterogeneousVector<StatementBase>& statements,
        SemanticCallStack& stack);

public:
    virtual StatementResult execute(SemanticCallStack& stack) = 0;
    virtual StatementType getStatementType() const = 0;
    virtual StatementBase* clone() const = 0;
    virtual ~StatementBase() = default;
};