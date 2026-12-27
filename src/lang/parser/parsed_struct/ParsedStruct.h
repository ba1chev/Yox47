#pragma once

#include <string>
#include <vector>
#include <cstddef>

#include "src/lang/parser/parsed_struct/ParsedField.h"
#include "src/lang/parser/parsed_expression/ParsedExpression.h"
#include "src/lang/parser/parsed_expression/ParsedExpressionType.h"


class ParsedStruct;

// the size of one value in bytes, the same as in C++
// zero if the type does not have a fixed size
// the structure is needed only if the type is a structure
size_t getTypeSize(const ParsedExpressionType type,
    const ParsedStruct* structure = nullptr);
// int_t for arr_t int_t and so on
ParsedExpressionType getElementType(const ParsedExpressionType arrayType);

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
    void addField(const ParsedField& field);
    void setFieldValues(const size_t index, const std::vector<ParsedExpression>& values);

    const std::string& getName() const;
    const std::vector<ParsedField>& getFields() const;
    // returning nullptr if there is no such field
    const ParsedField* findField(const std::string& name) const;
    // also in the structures which are inside
    bool hasConstantField() const;
    // together with the padding after the last field
    // so the next structure in the memory is aligned too
    size_t getSize() const;
};
