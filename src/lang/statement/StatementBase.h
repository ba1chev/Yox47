#pragma once

#include <cstddef>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementType.h"
#include "src/lang/statement/StatementResult.h"
#include "src/lang/semantic/SemanticCallStack.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class StatementBase {
protected:
    // the place in the source code, zero if it is not known
    size_t row = 0;
    size_t column = 0;

    // executing the statements one by one until
    // one of them does not finish normally
    // the variables declared by them die at the end
    // an error gets the position of the statement it comes from
    StatementResult executeStatements(HeterogeneousVector<StatementBase>& statements,
        SemanticCallStack& stack);
    // every error in them gets the position of its statement
    void compileStatements(HeterogeneousVector<StatementBase>& statements,
        CodeGenerator& generator);

public:
    void setPosition(const size_t row, const size_t column);
    virtual StatementResult execute(SemanticCallStack& stack) = 0;
    // writing assembly which does the same
    virtual void compile(CodeGenerator& generator) = 0;
    virtual StatementType getStatementType() const = 0;
    virtual StatementBase* clone() const = 0;
    virtual ~StatementBase() = default;
};