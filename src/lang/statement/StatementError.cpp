#include "src/lang/statement/StatementError.h"


StatementError::StatementError(const std::string& message,
    const SourcePosition& position):
        std::runtime_error(message + position.getText()) {}
