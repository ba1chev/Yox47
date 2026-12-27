#pragma once

#include <string>
#include <cstddef>

#include "src/lang/parser/parsed_struct/ParsedStruct.h"
#include "src/lang/parser/parsed_expression/ParsedExpressionType.h"


// everything the parser knows about one
// declared variable or constant
class SemanticSymbol {
private:
    std::string name = "";
    ParsedExpressionType type;
    bool isConstant = false;
    // the same as its place in the call stack
    size_t index = 0;
    // set only for a structure and for an array of structures, not owned
    const ParsedStruct* structure = nullptr;
    // the count of the elements, zero if it is not an
    // array or if the array is a parameter
    size_t arraySize = 0;

public:
    SemanticSymbol(const std::string& name, const ParsedExpressionType type,
        const bool isConstant, const size_t index,
        const ParsedStruct* structure = nullptr, const size_t arraySize = 0);

    const std::string& getName() const;
    ParsedExpressionType getType() const;
    bool getIsConstant() const;
    size_t getIndex() const;
    const ParsedStruct* getStructure() const;
    size_t getArraySize() const;
};
