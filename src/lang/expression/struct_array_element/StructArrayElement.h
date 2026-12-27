#pragma once

#include <cstddef>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


// array[index], where the elements of the array are structures
class StructArrayElement: public ExpressionBase<StructAddress> {
private:
    // both are not owned by the expression
    ExpressionBase<SemanticArrayBase*>* array = nullptr;
    ExpressionBase<size_t>* index = nullptr;
    // needed by the compiler, in bytes
    size_t structSize = 0;

public:
    StructArrayElement(ExpressionBase<SemanticArrayBase*>* array,
        ExpressionBase<size_t>* index, const size_t structSize);

    StructAddress evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ExpressionType getExpessionType() const override;
};
