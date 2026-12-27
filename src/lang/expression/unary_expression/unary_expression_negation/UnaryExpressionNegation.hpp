#pragma once

#include "src/lang/semantic/semantic_variable/CastNumber.hpp"
#include "src/lang/expression/unary_expression/UnaryExpressionType.h"
#include "src/lang/expression/unary_expression/UnaryExpressionBase.hpp"


template <class T>
class UnaryExpressionNegation: public UnaryExpressionBase<T> {
public:
    UnaryExpressionNegation(ExpressionBase<T>* operand);

    T evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<T>* clone() const override;
    UnaryExpressionType getUnaryExpressionType() const override;
};

template <class T>
UnaryExpressionNegation<T>::UnaryExpressionNegation(ExpressionBase<T>* operand):
    UnaryExpressionBase<T>("-", operand) {}

template <class T>
T UnaryExpressionNegation<T>::evaluate(SemanticCallStack& stack) const {
    return castNumber<T>(-BiggerNumber<T>(this->operand->evaluate(stack)));
}

template <class T>
ExpressionBase<T>* UnaryExpressionNegation<T>::clone() const {
    return new UnaryExpressionNegation<T>(*this);
}

template <class T>
UnaryExpressionType UnaryExpressionNegation<T>::getUnaryExpressionType() const {
    return UnaryExpressionType::Negation;
}
