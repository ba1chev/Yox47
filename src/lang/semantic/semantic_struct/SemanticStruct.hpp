#pragma once

#include <cstddef>
#include <cstring>

#include "src/lang/semantic/semantic_variable/SemanticVariable.hpp"


// the first byte of a structure
// its fields are placed after it in the same way as in C++
using StructAddress = char*;

// the offset is the count of the bytes before the field
template <class T>
T readField(const StructAddress structure, const size_t offset) {
    T value = T{};
    std::memcpy(&value, structure + offset, sizeof(T));
    return value;
}

template <class T>
void writeField(const StructAddress structure, const size_t offset, const T& value) {
    std::memcpy(structure + offset, &value, sizeof(T));
}

// owning the bytes of all fields
// the value of a structure is its address, so a parameter
// can point to it without copying the fields
class SemanticStruct: public SemanticVariable<StructAddress> {
public:
    // all bytes are zero at the start
    SemanticStruct(const size_t size);
    SemanticStruct(const SemanticStruct& other) = delete;
    SemanticStruct& operator = (const SemanticStruct& other) = delete;
    ~SemanticStruct() override;

    void write(std::ostream& os) const override;
    SemanticVariableBase* clone() const override;
};
