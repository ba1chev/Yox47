#pragma once

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementType.h"
#include "src/lang/statement/StatementResult.h"
#include "src/lang/semantic/SemanticCallStack.h"
#include "src/lang/utils/source_position/SourcePosition.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class StatementBase {
protected:
    // not known for the statements which are not in the source code
    SourcePosition position;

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
    void setPosition(const SourcePosition& position);
    virtual StatementResult execute(SemanticCallStack& stack) = 0;
    // writing assembly which does the same
    virtual void compile(CodeGenerator& generator) = 0;
    virtual StatementType getStatementType() const = 0;
    virtual StatementBase* clone() const = 0;
    virtual ~StatementBase() = default;
};