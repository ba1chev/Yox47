#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/expression/stream/StreamBase.h"


// while (stream >> variable)
// true if the reading is successful
class StreamExpressionCheck: public ExpressionBase<bool> {
private:
    // not owned by the expression
    ExpressionBase<const StreamBase*>* input = nullptr;

public:
    StreamExpressionCheck(ExpressionBase<const StreamBase*>* input);

    bool evaluate(SemanticCallStack& stack) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ExpressionType getExpessionType() const override;
};
