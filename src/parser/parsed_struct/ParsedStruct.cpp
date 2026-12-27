#include <stdexcept>

#include "src/parser/parsed_struct/ParsedStruct.h"


size_t getTypeSize(const ParsedExpressionType type) {
    switch (type) {
        case ParsedExpressionType::Int: {
            return sizeof(int);
        }
        case ParsedExpressionType::Size: {
            return sizeof(size_t);
        }
        case ParsedExpressionType::Float: {
            return sizeof(float);
        }
        case ParsedExpressionType::Char: {
            return sizeof(char);
        }
        case ParsedExpressionType::Bool: {
            return sizeof(bool);
        }
        default: {
            return 0;
        }
    }
}

// the first address after the offset which can be divided by the alignment
static size_t alignOffset(const size_t offset, const size_t alignment) {
    return (offset + alignment - 1) / alignment * alignment;
}


ParsedStruct::ParsedStruct(const std::string& name) {
    this->name = name;
}

void ParsedStruct::addField(const std::string& name, const ParsedExpressionType type,
    const bool isConstant, const ParsedExpression& value) {
    // the alignment of a simple type is the same as its size
    const size_t size = getTypeSize(type);
    if (size == 0) {
        throw std::runtime_error("The type cannot be a field");
    }
    const size_t offset = alignOffset(this->usedSize, size);
    this->fields.push_back(ParsedField(name, type, isConstant, value, offset));
    this->usedSize = offset + size;
    if (size > this->alignment) {
        this->alignment = size;
    }
}

const std::string& ParsedStruct::getName() const {
    return this->name;
}

const std::vector<ParsedField>& ParsedStruct::getFields() const {
    return this->fields;
}

const ParsedField* ParsedStruct::findField(const std::string& name) const {
    for (size_t i = 0; i < this->fields.size(); i++) {
        if (this->fields[i].getName() == name) {
            return &this->fields[i];
        }
    }
    return nullptr;
}

bool ParsedStruct::hasConstantField() const {
    for (size_t i = 0; i < this->fields.size(); i++) {
        if (this->fields[i].getIsConstant()) {
            return true;
        }
    }
    return false;
}

size_t ParsedStruct::getSize() const {
    return alignOffset(this->usedSize, this->alignment);
}
