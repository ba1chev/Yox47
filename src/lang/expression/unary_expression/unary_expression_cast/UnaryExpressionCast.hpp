#pragma once

#include "src/lang/semantic/semantic_variable/CastNumber.hpp"
#include "src/lang/expression/unary_expression/UnaryExpressionType.h"
#include "src/lang/expression/unary_expression/UnaryExpressionBase.hpp"


// T is the type of the operand
// R is the type after the cast
template <class T, class R>
class UnaryExpressionCast: public UnaryExpressionBase<T, R> {
public:
    UnaryExpressionCast(ExpressionBase<T>* operand);

    R evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<R>* clone() const override;
    UnaryExpressionType getUnaryExpressionType() const override;
};

template <class T, class R>
UnaryExpressionCast<T, R>::UnaryExpressionCast(ExpressionBase<T>* operand):
    UnaryExpressionBase<T, R>("(cast)", operand) {}

template <class T, class R>
R UnaryExpressionCast<T, R>::evaluate(SemanticCallStack& stack) const {
    return castNumber<R>(this->operand->evaluate(stack));
}

template <class T, class R>
ExpressionBase<R>* UnaryExpressionCast<T, R>::clone() const {
    return new UnaryExpressionCast<T, R>(*this);
}

template <class T, class R>
UnaryExpressionType UnaryExpressionCast<T, R>::getUnaryExpressionType() const {
    return UnaryExpressionType::Cast;
}
