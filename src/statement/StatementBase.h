#pragma once

#include "src/statement/StatementResult.h"
#include "src/statement/StatementType.h"


class StatementBase {
public:
    virtual StatementResult execute() = 0;
    virtual StatementType getStatementType() const = 0;
    virtual StatementBase* clone() const = 0;
    virtual ~StatementBase() = default;
};