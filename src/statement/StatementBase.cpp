#include "src/statement/StatementBase.h"
#include "src/statement/StatementError.h"


void StatementBase::setPosition(const size_t row, const size_t column) {
    this->row = row;
    this->column = column;
}

StatementResult StatementBase::executeStatements(HeterogeneousVector<StatementBase>& statements,
    SemanticCallStack& stack) {
    const size_t variablesCount = stack.getVariablesCount();
    StatementResult result = StatementResult::Normal;
    // stopping early so the result reaches the statement that handles it
    for (size_t i = 0; i < statements.getSize() && result == StatementResult::Normal; i++) {
        try {
            result = statements[i].execute(stack);
        } catch (const StatementError&) {
            // a statement inside of this one has added its position
            throw;
        } catch (const std::exception& error) {
            if (statements[i].row == 0) {
                throw;
            }
            throw StatementError(error.what(), statements[i].row, statements[i].column);
        }
    }
    stack.popVariablesTo(variablesCount);
    return result;
}

void StatementBase::compileStatements(HeterogeneousVector<StatementBase>& statements,
    CodeGenerator& generator) {
    const size_t oldRow = generator.getRow();
    const size_t oldColumn = generator.getColumn();
    generator.enterBlock();
    for (size_t i = 0; i < statements.getSize(); i++) {
        if (statements[i].row != 0) {
            generator.setPosition(statements[i].row, statements[i].column);
        }
        statements[i].compile(generator);
        generator.setPosition(oldRow, oldColumn);
    }
    generator.leaveBlock();
}

void StatementBase::compile(CodeGenerator& generator) {
    throw generator.createError("This statement cannot be compiled yet");
}
