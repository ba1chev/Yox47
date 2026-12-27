#include "src/lang/statement/continue/Continue.h"


StatementResult Continue::execute(SemanticCallStack& stack) {
    // the outer loop handles the result
    return StatementResult::Continue;
}

StatementBase* Continue::clone() const {
    return new Continue(*this);
}

StatementType Continue::getStatementType() const {
    return StatementType::Continue;
}

void Continue::compile(CodeGenerator& generator) {
    generator.jumpToContinue();
}
