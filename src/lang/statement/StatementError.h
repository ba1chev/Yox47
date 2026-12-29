#pragma once

#include <string>
#include <stdexcept>

#include "src/lang/utils/source_position/SourcePosition.h"


// an error from the running program which
// already knows the position of its statement
class StatementError: public std::runtime_error {
public:
    StatementError(const std::string& message,
        const SourcePosition& position);
};
