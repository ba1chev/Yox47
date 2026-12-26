#include "src/statement/break/Break.h"


StatementResult Break::execute() {
    return StatementResult::Break;
}

StatementBase* Break::clone() const {
    return new Break(*this);
}

StatementType Break::getStatementType() const {
    return StatementType::Break;
}
