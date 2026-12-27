#pragma once

#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


// a whole array which lives in a structure
// the variable is hidden and only points to the elements
class VariableArrayField: public VariableBase<SemanticArrayBase*> {
private:
    // not owned by the variable
    ExpressionBase<StructAddress>* structure = nullptr;
    size_t offset = 0;
    size_t arraySize = 0;

public:
    VariableArrayField(const std::string& variableName, const size_t variableIndex,
        ExpressionBase<StructAddress>* structure, const size_t offset,
        const size_t arraySize);

    SemanticArrayBase* evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
};
