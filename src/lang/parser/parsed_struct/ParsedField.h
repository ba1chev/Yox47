#pragma once

#include <string>
#include <vector>
#include <cstddef>

#include "src/lang/parser/parsed_expression/ParsedExpression.h"
#include "src/lang/parser/parsed_expression/ParsedExpressionType.h"


// everything the parser knows about one field of a structure
class ParsedField {
private:
    std::string name = "";
    ParsedExpressionType type;
    // set only for a structure and for an array of structures, not owned
    const ParsedStruct* structure = nullptr;
    // the count of the elements, zero if it is not an array
    size_t arraySize = 0;
    bool isConstant = false;
    // the values of the field in every new structure
    // one if the field is not an array
    // empty for a structure which takes the first values of its own fields
    std::vector<ParsedExpression> values;
    // how many bytes are before the field
    size_t offset = 0;

public:
    ParsedField(const std::string& name, const ParsedExpressionType type,
        const ParsedStruct* structure, const size_t arraySize, const bool isConstant,
        const std::vector<ParsedExpression>& values);

    const std::string& getName() const;
    ParsedExpressionType getType() const;
    const ParsedStruct* getStructure() const;
    size_t getArraySize() const;
    bool getIsConstant() const;
    const std::vector<ParsedExpression>& getValues() const;
    size_t getOffset() const;
    void setOffset(const size_t offset);
    void setValues(const std::vector<ParsedExpression>& values);
};
