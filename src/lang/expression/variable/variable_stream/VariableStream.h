#pragma once

#include "src/lang/expression/stream/StreamBase.h"
#include "src/lang/expression/variable/VariableBase.hpp"


// keeping only which stream is used, never owning it
class VariableStream: public VariableBase<const StreamBase*> {
public:
    VariableStream(const std::string& variableName,
        const size_t variableIndex);

    const StreamBase* evaluate(SemanticCallStack& stack) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
};
