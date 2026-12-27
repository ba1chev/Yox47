#pragma once

#include <cstddef>
#include <cstring>
#include <stdexcept>

#include "src/semantic/semantic_variable/SemanticVariable.hpp"


// one block of bytes with all fields, placed as in C++
// the value of a structure is the structure itself, so a
// parameter can point to it without copying the fields
class SemanticStruct: public SemanticVariable<SemanticStruct*> {
private:
    char* bytes = nullptr;
    size_t size = 0;

    void checkField(const size_t offset, const size_t fieldSize) const;

public:
    // all bytes are zero at the start
    SemanticStruct(const size_t size);
    SemanticStruct(const SemanticStruct& other) = delete;
    SemanticStruct& operator = (const SemanticStruct& other) = delete;
    ~SemanticStruct() override;

    // the offset is the place of the field in the block
    template <class T>
    T getField(const size_t offset) const;
    template <class T>
    void setField(const size_t offset, const T& value);
    // both structures must have the same size
    void copyFields(const SemanticStruct& other);

    size_t getSize() const;
    void write(std::ostream& os) const override;
    SemanticVariableBase* clone() const override;
};

template <class T>
T SemanticStruct::getField(const size_t offset) const {
    this->checkField(offset, sizeof(T));
    T value = T{};
    std::memcpy(&value, this->bytes + offset, sizeof(T));
    return value;
}

template <class T>
void SemanticStruct::setField(const size_t offset, const T& value) {
    this->checkField(offset, sizeof(T));
    std::memcpy(this->bytes + offset, &value, sizeof(T));
}
