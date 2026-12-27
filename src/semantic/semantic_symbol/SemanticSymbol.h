#pragma once

#include <string>
#include <cstddef>

#include "src/parser/parsed_expression/ParsedExpressionType.h"


// everything the parser knows about one
// declared variable or constant
class SemanticSymbol {
private:
    std::string name = "";
    ParsedExpressionType type;
    bool isConstant = false;
    // the same as its place in the call stack
    size_t index = 0;

public:
    SemanticSymbol(const std::string& name, const ParsedExpressionType type,
        const bool isConstant, const size_t index);

    const std::string& getName() const;
    ParsedExpressionType getType() const;
    bool getIsConstant() const;
    size_t getIndex() const;
};
