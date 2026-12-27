#include <stdexcept>

#include "src/lang/parser/parsed_struct/ParsedStruct.h"


size_t getTypeSize(const ParsedExpressionType type, const ParsedStruct* structure) {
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
        case ParsedExpressionType::Struct: {
            return structure->getSize();
        }
        default: {
            return 0;
        }
    }
}

ParsedExpressionType getElementType(const ParsedExpressionType arrayType) {
    switch (arrayType) {
        case ParsedExpressionType::IntArray: {
            return ParsedExpressionType::Int;
        }
        case ParsedExpressionType::SizeArray: {
            return ParsedExpressionType::Size;
        }
        case ParsedExpressionType::FloatArray: {
            return ParsedExpressionType::Float;
        }
        case ParsedExpressionType::CharArray: {
            return ParsedExpressionType::Char;
        }
        case ParsedExpressionType::BoolArray: {
            return ParsedExpressionType::Bool;
        }
        case ParsedExpressionType::StructArray: {
            return ParsedExpressionType::Struct;
        }
        default: {
            throw std::runtime_error("The type is not an array");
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

void ParsedStruct::addField(const ParsedField& field) {
    ParsedExpressionType type = field.getType();
    size_t count = 1;
    if (field.getArraySize() != 0) {
        type = getElementType(type);
        count = field.getArraySize();
    }
    const size_t size = getTypeSize(type, field.getStructure());
    if (size == 0) {
        throw std::runtime_error("The type cannot be a field");
    }
    // the alignment of a simple type is the same as its size
    size_t alignment = size;
    if (type == ParsedExpressionType::Struct) {
        alignment = field.getStructure()->alignment;
    }

    const size_t offset = alignOffset(this->usedSize, alignment);
    this->fields.push_back(field);
    this->fields.back().setOffset(offset);
    this->usedSize = offset + size * count;
    if (alignment > this->alignment) {
        this->alignment = alignment;
    }
}

void ParsedStruct::setFieldValues(const size_t index,
    const std::vector<ParsedExpression>& values) {
    if (index >= this->fields.size()) {
        throw std::runtime_error("There is no such field");
    }
    this->fields[index].setValues(values);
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
        const ParsedStruct* structure = this->fields[i].getStructure();
        if (this->fields[i].getIsConstant() || (structure && structure->hasConstantField())) {
            return true;
        }
    }
    return false;
}

size_t ParsedStruct::getSize() const {
    return alignOffset(this->usedSize, this->alignment);
}
