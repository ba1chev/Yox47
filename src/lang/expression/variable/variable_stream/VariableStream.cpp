#include "src/lang/expression/variable/variable_stream/VariableStream.h"


VariableStream::VariableStream(const std::string& variableName,
    const size_t variableIndex): VariableBase(variableName, variableIndex) {}

const StreamBase* VariableStream::evaluate(SemanticCallStack& stack) const {
    // throwing an error if the stored variable is of another type
    return dynamic_cast<SemanticVariable<const StreamBase*>&>(
        stack.getVariable(this->variableIndex)).getValue();
}

void VariableStream::write(std::ostream& os) const {
    os << "[STREAM][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

ExpressionBase<const StreamBase*>* VariableStream::clone() const {
    return new VariableStream(*this);
}

VariableType VariableStream::getVariableType() const {
    return VariableType::Stream;
}
