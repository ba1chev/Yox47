#pragma once

#include <string>
#include <vector>
#include <cstddef>

#include "src/lang/semantic/semantic_symbol/SemanticSymbol.h"


// the names visible at the moment, ordered in the
// same way as their values in the call stack
class SemanticScope {
private:
    std::vector<SemanticSymbol> symbols;
    // where the names of every open block start
    std::vector<size_t> blockStarts;

public:
    void enterBlock();
    // forgetting the names declared in the block
    void leaveBlock();

    void declare(const std::string& name, const ParsedExpressionType type,
        const bool isConstant, const ParsedStruct* structure = nullptr,
        const size_t arraySize = 0);
    bool isDeclaredInBlock(const std::string& name) const;
    // returning nullptr if the name is not visible
    const SemanticSymbol* find(const std::string& name) const;
};
