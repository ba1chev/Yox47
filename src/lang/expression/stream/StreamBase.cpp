#include <stdexcept>

#include "src/lang/expression/stream/StreamBase.h"


void StreamBase::writeValue(const SemanticVariableBase& value) const {
    throw std::runtime_error("The stream is not for output");
}

void StreamBase::readValue(SemanticVariableBase& value) const {
    throw std::runtime_error("The stream is not for input");
}

const StreamBase* StreamBase::evaluate(SemanticCallStack& stack) const {
    return this;
}

ExpressionType StreamBase::getExpessionType() const {
    return ExpressionType::Stream;
}
