#pragma once

#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"


// the name of a structure, never owning its fields
class VariableStruct: public VariableBase<StructAddress> {
public:
    VariableStruct(const std::string& variableName,
        const size_t variableIndex);

    StructAddress evaluate(SemanticCallStack& stack) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
};
