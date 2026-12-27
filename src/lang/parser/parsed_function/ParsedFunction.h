#pragma once

#include <string>
#include <vector>
#include <cstddef>

#include "src/lang/statement/StatementBase.h"
#include "src/lang/parser/parsed_struct/ParsedStruct.h"
#include "src/lang/semantic/semantic_symbol/SemanticSymbol.h"
#include "src/lang/parser/parsed_expression/ParsedExpressionType.h"


// everything the parser knows about a function
// before it starts reading the bodies
class ParsedFunction {
private:
    std::string name = "";
    ParsedExpressionType returnType;
    // set only if the function returns a structure, not owned
    const ParsedStruct* returnStructure = nullptr;
    std::vector<SemanticSymbol> parameters;
    // the function declaration, owned by the program
    // its template type is the same as the return type
    StatementBase* function = nullptr;
    // the index of the token where the body starts
    size_t bodyPosition = 0;

public:
    ParsedFunction(const std::string& name, const ParsedExpressionType returnType,
        const ParsedStruct* returnStructure,
        const std::vector<SemanticSymbol>& parameters,
        StatementBase* function, const size_t bodyPosition);

    const std::string& getName() const;
    ParsedExpressionType getReturnType() const;
    const ParsedStruct* getReturnStructure() const;
    const std::vector<SemanticSymbol>& getParameters() const;
    StatementBase* getFunction() const;
    size_t getBodyPosition() const;
};
