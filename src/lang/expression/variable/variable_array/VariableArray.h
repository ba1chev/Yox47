#pragma once

#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


// the name of an array, never owning its elements
class VariableArray: public VariableBase<SemanticArrayBase*> {
public:
    VariableArray(const std::string& variableName,
        const size_t variableIndex);

    SemanticArrayBase* evaluate(SemanticCallStack& stack) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
};
