#include "src/statement/StatementBase.h"


StatementResult StatementBase::executeStatements(HeterogeneousVector<StatementBase>& statements) {
    for (size_t i = 0; i < statements.getSize(); i++) {
        const StatementResult result = statements[i].execute();
        // stopping early so the result reaches the statement that handles it
        if (result != StatementResult::Normal) {
            return result;
        }
    }
    return StatementResult::Normal;
}
