#include "src/statement/break/Break.h"


StatementResult Break::execute() {
    // the outer loop or switch handles the result
    return StatementResult::Break;
}

StatementBase* Break::clone() const {
    return new Break(*this);
}

StatementType Break::getStatementType() const {
    return StatementType::Break;
}
