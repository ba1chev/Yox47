#pragma once

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"


// copying all fields from one structure to another
// the result is the changed structure
class StructCopy: public ExpressionBase<StructAddress> {
private:
    // both are not owned by the expression
    ExpressionBase<StructAddress>* destination = nullptr;
    ExpressionBase<StructAddress>* source = nullptr;
    // in bytes
    size_t size = 0;

public:
    StructCopy(ExpressionBase<StructAddress>* destination,
        ExpressionBase<StructAddress>* source, const size_t size);

    StructAddress evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ExpressionType getExpessionType() const override;
};
