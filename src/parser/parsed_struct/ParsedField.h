#pragma once

#include <string>
#include <cstddef>

#include "src/parser/parsed_expression/ParsedExpression.h"
#include "src/parser/parsed_expression/ParsedExpressionType.h"


// everything the parser knows about one field of a structure
class ParsedField {
private:
    std::string name = "";
    ParsedExpressionType type;
    bool isConstant = false;
    // the value of the field in every new structure
    ParsedExpression value;
    // how many bytes are before the field
    size_t offset = 0;

public:
    ParsedField(const std::string& name, const ParsedExpressionType type,
        const bool isConstant, const ParsedExpression& value, const size_t offset);

    const std::string& getName() const;
    ParsedExpressionType getType() const;
    bool getIsConstant() const;
    const ParsedExpression& getValue() const;
    size_t getOffset() const;
};
