#include "src/lang/statement/StatementError.h"


StatementError::StatementError(const std::string& message,
    const size_t row, const size_t column):
        std::runtime_error(message + " at row " + std::to_string(row) +
            ", column " + std::to_string(column)) {}
