#pragma once

#include <cstddef>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


// giving the first values to many structures, placed one after another
class StructInitialization: public StatementBase {
private:
    // the expressions are not owned by the statement
    ExpressionBase<StructAddress>* firstStruct = nullptr;
    // two hidden variables
    // the current structure and the end of the last one
    VariableBase<StructAddress>* current = nullptr;
    VariableBase<StructAddress>* end = nullptr;
    size_t count = 0;
    size_t structSize = 0;
    // false if the hidden variables are declared before the statement
    // otherwise they are alive only in it
    bool isDeclaration = true;
    // changing the fields of the current structure
    HeterogeneousVector<StatementBase> fieldValues;

public:
    StructInitialization(ExpressionBase<StructAddress>* firstStruct,
        VariableBase<StructAddress>* current, VariableBase<StructAddress>* end,
        const size_t count, const size_t structSize, const bool isDeclaration,
        const HeterogeneousVector<StatementBase>& fieldValues);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
