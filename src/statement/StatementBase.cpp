#include "src/statement/StatementBase.h"


StatementResult StatementBase::executeStatements(HeterogeneousVector<StatementBase>& statements,
    SemanticCallStack& stack) {
    const size_t variablesCount = stack.getVariablesCount();
    StatementResult result = StatementResult::Normal;
    // stopping early so the result reaches the statement that handles it
    for (size_t i = 0; i < statements.getSize() && result == StatementResult::Normal; i++) {
        result = statements[i].execute(stack);
    }
    stack.popVariablesTo(variablesCount);
    return result;
}
