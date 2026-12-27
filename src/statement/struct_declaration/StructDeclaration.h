#pragma once

#include <cstddef>

#include "src/compiler/CodeGenerator.h"
#include "src/statement/StatementBase.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


// var struct_t A a
class StructDeclaration: public StatementBase {
private:
    // in bytes, together with the padding
    size_t size = 0;
    // the assignments which give the fields their first values
    HeterogeneousVector<StatementBase> fieldValues;

public:
    StructDeclaration(const size_t size,
        const HeterogeneousVector<StatementBase>& fieldValues);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
