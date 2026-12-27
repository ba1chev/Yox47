#include "src/lang/statement/break/Break.h"


StatementResult Break::execute(SemanticCallStack& stack) {
    // the outer loop or switch handles the result
    return StatementResult::Break;
}

StatementBase* Break::clone() const {
    return new Break(*this);
}

StatementType Break::getStatementType() const {
    return StatementType::Break;
}

void Break::compile(CodeGenerator& generator) {
    generator.jumpToBreak();
}
