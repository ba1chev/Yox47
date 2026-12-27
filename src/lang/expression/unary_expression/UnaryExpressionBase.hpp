#pragma once

#include <string>
#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionType.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/unary_expression/UnaryExpressionType.h"


// T is the type of the operand
// R is the type of the result
template <class T, class R = T>
class UnaryExpressionBase: public ExpressionBase<R> {
protected:
    // the operand is not owned by the expression
    ExpressionBase<T>* operand = nullptr;
    std::string unaryOperator;

public:
    UnaryExpressionBase(const std::string& unaryOperator,
        ExpressionBase<T>* operand);

    void write(std::ostream& os) const override;
    void compile(CodeGenerator& generator) const override;
    ExpressionType getExpessionType() const override;
    virtual UnaryExpressionType getUnaryExpressionType() const = 0;
};

template <class T, class R>
UnaryExpressionBase<T, R>::UnaryExpressionBase(const std::string& unaryOperator,
    ExpressionBase<T>* operand):
        ExpressionBase<R>() {
    if (!operand) {
        throw std::runtime_error("Nullptr detected");
    }
    this->operand = operand;
    this->unaryOperator = unaryOperator;
}

template <class T, class R>
void UnaryExpressionBase<T, R>::write(std::ostream& os) const {
    os << this->unaryOperator << *this->operand;
}

template <class T, class R>
ExpressionType UnaryExpressionBase<T, R>::getExpessionType() const {
    return ExpressionType::UnaryExpression;
}

template <class T, class R>
void UnaryExpressionBase<T, R>::compile(CodeGenerator& generator) const {
    this->operand->compile(generator);
    switch (this->getUnaryExpressionType()) {
        case UnaryExpressionType::Negation: {
            generator.negate(getValueType<T>());
            break;
        }
        case UnaryExpressionType::Not: {
            generator.invert();
            break;
        }
        case UnaryExpressionType::Cast: {
            generator.cast(getValueType<T>(), getValueType<R>());
            break;
        }
    }
}
