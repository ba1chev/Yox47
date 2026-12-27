#pragma once

#include <cstddef>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


// {1, 2} in an expression, where a structure is needed
// the fields are placed in a hidden structure
class StructValue: public ExpressionBase<StructAddress> {
private:
    // not owned by the expression
    ExpressionBase<StructAddress>* structure = nullptr;
    // in bytes
    size_t size = 0;
    // the statements which change the fields of the hidden structure
    // mutable because executing a statement is not const
    mutable HeterogeneousVector<StatementBase> fieldValues;

public:
    StructValue(ExpressionBase<StructAddress>* structure, const size_t size,
        const HeterogeneousVector<StatementBase>& fieldValues);

    StructAddress evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ExpressionType getExpessionType() const override;
};
