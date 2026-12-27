#pragma once

#include "src/compiler/CodeGenerator.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/semantic/semantic_struct/SemanticStruct.hpp"


// copying all fields from one structure to another
// the result is the changed structure
class StructCopy: public ExpressionBase<SemanticStruct*> {
private:
    // both are not owned by the expression
    ExpressionBase<SemanticStruct*>* destination = nullptr;
    ExpressionBase<SemanticStruct*>* source = nullptr;
    // needed by the compiler, in bytes
    size_t size = 0;

public:
    StructCopy(ExpressionBase<SemanticStruct*>* destination,
        ExpressionBase<SemanticStruct*>* source, const size_t size);

    SemanticStruct* evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ExpressionType getExpessionType() const override;
};
