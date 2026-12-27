#pragma once

#include "src/lang/statement/StatementBase.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class Block: public StatementBase {
private:
    // the statements between { and }
    HeterogeneousVector<StatementBase> blockBody;

public:
    Block(const HeterogeneousVector<StatementBase>& blockBody);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
