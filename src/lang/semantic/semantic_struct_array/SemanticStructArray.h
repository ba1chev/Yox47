#pragma once

#include <cstddef>

#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


// the structures are placed one after another
class SemanticStructArray: public SemanticArrayBase {
private:
    StructAddress structures = nullptr;
    size_t size = 0;
    // the size of one structure in bytes
    size_t structSize = 0;
    // false if the structures are a part of another structure
    bool isOwner = false;

public:
    // all bytes are zero at the start
    SemanticStructArray(const size_t size, const size_t structSize,
        const bool isOwner);
    ~SemanticStructArray() override;

    StructAddress getElement(const size_t index) const;
    size_t getSize() const override;
    void setAddress(char* address) override;
};
