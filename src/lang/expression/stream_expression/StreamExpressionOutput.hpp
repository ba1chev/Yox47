#pragma once

#include <stdexcept>
#include <type_traits>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/stream/StreamBase.h"
#include "src/lang/semantic/semantic_variable/SemanticVariable.hpp"


// stream << expression
// T is the type of the printed value
template <class T>
class StreamExpressionOutput: public ExpressionBase<const StreamBase*> {
private:
    // the operands are not owned by the expression
    ExpressionBase<const StreamBase*>* stream = nullptr;
    ExpressionBase<T>* expression = nullptr;

public:
    StreamExpressionOutput(ExpressionBase<const StreamBase*>* stream,
        ExpressionBase<T>* expression);

    // returning the same stream so the next operator can use it
    const StreamBase* evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase<const StreamBase*>* clone() const override;
    ExpressionType getExpessionType() const override;
};

template <class T>
StreamExpressionOutput<T>::StreamExpressionOutput(ExpressionBase<const StreamBase*>* stream,
    ExpressionBase<T>* expression):
        ExpressionBase<const StreamBase*>() {
    if (!stream || !expression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->stream = stream;
    this->expression = expression;
}

template <class T>
const StreamBase* StreamExpressionOutput<T>::evaluate(SemanticCallStack& stack) const {
    // the left side is printed first
    const StreamBase* os = this->stream->evaluate(stack);
    if constexpr (std::is_pointer<T>::value) {
        // an array is printed without copying it
        os->writeValue(*this->expression->evaluate(stack));
    } else {
        os->writeValue(SemanticVariable<T>(this->expression->evaluate(stack)));
    }
    return os;
}

template <class T>
void StreamExpressionOutput<T>::write(std::ostream& os) const {
    os << "(" << *this->stream << " << " << *this->expression << ")";
}

template <class T>
ExpressionBase<const StreamBase*>* StreamExpressionOutput<T>::clone() const {
    return new StreamExpressionOutput<T>(*this);
}

template <class T>
ExpressionType StreamExpressionOutput<T>::getExpessionType() const {
    return ExpressionType::StreamExpression;
}

template <class T>
void StreamExpressionOutput<T>::compile(CodeGenerator& generator) const {
    // one copy of the stream is for the printing
    // and the other one is for the next operator
    this->stream->compile(generator);
    generator.push();
    generator.push();
    this->expression->compile(generator);
    generator.pop();
    generator.print(getValueType<T>());
    generator.popResult();
}
