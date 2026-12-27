#include "src/lang/parser/parsed_struct/ParsedField.h"


ParsedField::ParsedField(const std::string& name, const ParsedExpressionType type,
    const ParsedStruct* structure, const size_t arraySize, const bool isConstant,
    const std::vector<ParsedExpression>& values) {
    this->name = name;
    this->type = type;
    this->structure = structure;
    this->arraySize = arraySize;
    this->isConstant = isConstant;
    this->values = values;
}

const std::string& ParsedField::getName() const {
    return this->name;
}

ParsedExpressionType ParsedField::getType() const {
    return this->type;
}

const ParsedStruct* ParsedField::getStructure() const {
    return this->structure;
}

size_t ParsedField::getArraySize() const {
    return this->arraySize;
}

bool ParsedField::getIsConstant() const {
    return this->isConstant;
}

const std::vector<ParsedExpression>& ParsedField::getValues() const {
    return this->values;
}

size_t ParsedField::getOffset() const {
    return this->offset;
}

void ParsedField::setOffset(const size_t offset) {
    this->offset = offset;
}

void ParsedField::setValues(const std::vector<ParsedExpression>& values) {
    this->values = values;
}
