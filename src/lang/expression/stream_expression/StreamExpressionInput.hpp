#pragma once

#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/stream/StreamBase.h"
#include "src/lang/expression/variable/VariableBase.hpp"


// stream >> variable
// T is the type of the variable
template <class T>
class StreamExpressionInput: public ExpressionBase<const StreamBase*> {
private:
    // the operands are not owned by the expression
    ExpressionBase<const StreamBase*>* stream = nullptr;
    VariableBase<T>* variable = nullptr;

public:
    StreamExpressionInput(ExpressionBase<const StreamBase*>* stream,
        VariableBase<T>* variable);

    // returning the same stream so the next operator can use it
    const StreamBase* evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase<const StreamBase*>* clone() const override;
    ExpressionType getExpessionType() const override;
};

template <class T>
StreamExpressionInput<T>::StreamExpressionInput(ExpressionBase<const StreamBase*>* stream,
    VariableBase<T>* variable):
        ExpressionBase<const StreamBase*>() {
    if (!stream || !variable) {
        throw std::runtime_error("Nullptr detected");
    }
    this->stream = stream;
    this->variable = variable;
}

template <class T>
const StreamBase* StreamExpressionInput<T>::evaluate(SemanticCallStack& stack) const {
    const StreamBase* is = this->stream->evaluate(stack);
    // the variable can be an element of an array as well
    SemanticVariable<T> value(T{});
    is->readValue(value);
    this->variable->setVariableValue(stack, value.getValue());
    return is;
}

template <class T>
void StreamExpressionInput<T>::write(std::ostream& os) const {
    os << "(" << *this->stream << " >> " << *this->variable << ")";
}

template <class T>
ExpressionBase<const StreamBase*>* StreamExpressionInput<T>::clone() const {
    return new StreamExpressionInput<T>(*this);
}

template <class T>
ExpressionType StreamExpressionInput<T>::getExpessionType() const {
    return ExpressionType::StreamExpression;
}

template <class T>
void StreamExpressionInput<T>::compile(CodeGenerator& generator) const {
    this->stream->compile(generator);
    generator.read(getValueType<T>());
    this->variable->compileAssignment(generator);
    // the stream is kept for the next operator
    generator.popResult();
}
