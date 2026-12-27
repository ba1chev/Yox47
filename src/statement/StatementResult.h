#pragma once


// telling the outer statements
// how the current one has finished
enum class StatementResult {
    Normal = 0,
    Break = 1,
    Continue = 2,
    Return = 3
};
