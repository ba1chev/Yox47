#pragma once

#include <cstddef>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


// var arr_t struct_t A array[3] = {}
class StructArrayDeclaration: public StatementBase {
private:
    size_t size = 0;
    // the size of one structure in bytes
    size_t structSize = 0;
    // the statements which give the elements their first values
    HeterogeneousVector<StatementBase> elementValues;

public:
    StructArrayDeclaration(const size_t size, const size_t structSize,
        const HeterogeneousVector<StatementBase>& elementValues);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
