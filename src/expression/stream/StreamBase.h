#pragma once

#include "src/expression/ExpressionType.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/stream/StreamType.h"
#include "src/semantic/semantic_variable/SemanticVariableBase.h"


// the value of a stream is the stream itself
class StreamBase: public ExpressionBase<const StreamBase*> {
public:
    // every stream works only in one direction
    // so both are an error by default
    virtual void writeValue(const SemanticVariableBase& value) const;
    virtual void readValue(SemanticVariableBase& value) const;

    const StreamBase* evaluate(SemanticCallStack& stack) const override;
    ExpressionType getExpessionType() const override;
    virtual StreamType getStreamType() const = 0;
};
