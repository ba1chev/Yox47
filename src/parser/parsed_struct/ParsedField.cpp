#include "src/parser/parsed_struct/ParsedField.h"


ParsedField::ParsedField(const std::string& name, const ParsedExpressionType type,
    const bool isConstant, const ParsedExpression& value, const size_t offset): value(value) {
    this->name = name;
    this->type = type;
    this->isConstant = isConstant;
    this->offset = offset;
}

const std::string& ParsedField::getName() const {
    return this->name;
}

ParsedExpressionType ParsedField::getType() const {
    return this->type;
}

bool ParsedField::getIsConstant() const {
    return this->isConstant;
}

const ParsedExpression& ParsedField::getValue() const {
    return this->value;
}

size_t ParsedField::getOffset() const {
    return this->offset;
}
