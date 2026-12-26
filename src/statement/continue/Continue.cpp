#include "src/statement/continue/Continue.h"


StatementResult Continue::execute() {
    return StatementResult::Continue;
}

StatementBase* Continue::clone() const {
    return new Continue(*this);
}

StatementType Continue::getStatementType() const {
    return StatementType::Continue;
}
