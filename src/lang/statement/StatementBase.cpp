#include "src/lang/statement/StatementBase.h"
#include "src/lang/statement/StatementError.h"


void StatementBase::setPosition(const SourcePosition& position) {
    this->position = position;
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
            if (!statements[i].position.isKnown()) {
                throw;
            }
            throw StatementError(error.what(), statements[i].position);
        }
    }
    stack.popVariablesTo(variablesCount);
    return result;
}

void StatementBase::compileStatements(HeterogeneousVector<StatementBase>& statements,
    CodeGenerator& generator) {
    const SourcePosition oldPosition = generator.getPosition();
    generator.enterBlock();
    for (size_t i = 0; i < statements.getSize(); i++) {
        if (statements[i].position.isKnown()) {
            generator.setPosition(statements[i].position);
        }
        statements[i].compile(generator);
        generator.setPosition(oldPosition);
    }
    generator.leaveBlock();
}
