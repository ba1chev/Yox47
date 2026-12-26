#pragma once

#include "src/statement/StatementBase.h"


class Continue: public StatementBase {
public:
    StatementResult execute() override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
