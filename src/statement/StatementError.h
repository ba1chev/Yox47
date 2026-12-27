#pragma once

#include <string>
#include <cstddef>
#include <stdexcept>


// an error from the running program which
// already knows the position of its statement
class StatementError: public std::runtime_error {
public:
    StatementError(const std::string& message,
        const size_t row, const size_t column);
};
