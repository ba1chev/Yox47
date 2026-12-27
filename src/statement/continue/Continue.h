#pragma once

#include "src/statement/StatementBase.h"


class Continue: public StatementBase {
public:
    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
