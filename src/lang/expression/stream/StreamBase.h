#pragma once

#include "src/lang/expression/ExpressionType.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/stream/StreamType.h"
#include "src/lang/semantic/semantic_variable/SemanticVariableBase.h"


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
