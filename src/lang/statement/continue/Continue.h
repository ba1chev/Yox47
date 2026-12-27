#pragma once

#include "src/lang/statement/StatementBase.h"


class Continue: public StatementBase {
public:
    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
