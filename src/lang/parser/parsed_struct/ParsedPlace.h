#pragma once

#include <string>
#include <cstddef>

#include "src/lang/parser/parsed_struct/ParsedStruct.h"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/parser/parsed_expression/ParsedExpressionType.h"


// the place which the parser has reached in a.b[1].c
// it can be a simple value, an array or another structure
struct ParsedPlace {
    // the last read name
    std::string name = "";
    ParsedExpressionType type = ParsedExpressionType::Struct;
    // which structure it is, also for an array of structures
    const ParsedStruct* structure = nullptr;
    // the count of the elements, zero if it is not an array
    size_t arraySize = 0;
    bool isConstant = false;
    // the place is after offset bytes from the address
    ExpressionBase<StructAddress>* address = nullptr;
    size_t offset = 0;
};
