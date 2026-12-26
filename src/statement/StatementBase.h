#pragma once

#include "src/statement/StatementType.h"


class StatementBase {
public:
    virtual void execute() = 0;
    virtual StatementType getStatementType() const = 0;
    virtual StatementBase* clone() const = 0;
    virtual ~StatementBase() = default;
};