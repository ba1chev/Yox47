#pragma once

#include <cstddef>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"


// the address of something which lives in a structure
// another structure or one element of an array
class StructPart: public ExpressionBase<StructAddress> {
private:
    // both are not owned by the expression
    ExpressionBase<StructAddress>* structure = nullptr;
    // nullptr if the part is not in an array
    ExpressionBase<size_t>* index = nullptr;
    size_t offset = 0;
    // the count of the elements and the size of one of them in bytes
    size_t arraySize = 0;
    size_t elementSize = 0;

public:
    StructPart(ExpressionBase<StructAddress>* structure, const size_t offset);
    // the offset is the place of the whole array
    StructPart(ExpressionBase<StructAddress>* structure, const size_t offset,
        ExpressionBase<size_t>* index, const size_t arraySize, const size_t elementSize);

    StructAddress evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ExpressionType getExpessionType() const override;
};
