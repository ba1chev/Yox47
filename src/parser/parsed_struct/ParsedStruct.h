#pragma once

#include <string>
#include <vector>
#include <cstddef>

#include "src/parser/parsed_struct/ParsedField.h"
#include "src/parser/parsed_expression/ParsedExpression.h"
#include "src/parser/parsed_expression/ParsedExpressionType.h"


// the size of one value in bytes, the same as in C++
// zero if the type does not have a fixed size
size_t getTypeSize(const ParsedExpressionType type);

// everything the parser knows about a structure
// the fields are placed in memory in the same way as in C++
class ParsedStruct {
private:
    std::string name = "";
    std::vector<ParsedField> fields;
    // the end of the last field, without the padding after it
    size_t usedSize = 0;
    // the biggest alignment of a field
    size_t alignment = 1;

public:
    ParsedStruct(const std::string& name);

    // placed right after the other fields
    // on the first address which its type can use
    void addField(const std::string& name, const ParsedExpressionType type,
        const bool isConstant, const ParsedExpression& value);

    const std::string& getName() const;
    const std::vector<ParsedField>& getFields() const;
    // returning nullptr if there is no such field
    const ParsedField* findField(const std::string& name) const;
    bool hasConstantField() const;
    // together with the padding after the last field
    // so the next structure in the memory is aligned too
    size_t getSize() const;
};
