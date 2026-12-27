#pragma once

#include "src/lang/expression/unary_expression/UnaryExpressionType.h"
#include "src/lang/expression/unary_expression/UnaryExpressionBase.hpp"


template <class T>
class UnaryExpressionNot: public UnaryExpressionBase<T, bool> {
public:
    UnaryExpressionNot(ExpressionBase<T>* operand);

    bool evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<bool>* clone() const override;
    UnaryExpressionType getUnaryExpressionType() const override;
};

template <class T>
UnaryExpressionNot<T>::UnaryExpressionNot(ExpressionBase<T>* operand):
    UnaryExpressionBase<T, bool>("!", operand) {}

template <class T>
bool UnaryExpressionNot<T>::evaluate(SemanticCallStack& stack) const {
    return !this->operand->evaluate(stack);
}

template <class T>
ExpressionBase<bool>* UnaryExpressionNot<T>::clone() const {
    return new UnaryExpressionNot<T>(*this);
}

template <class T>
UnaryExpressionType UnaryExpressionNot<T>::getUnaryExpressionType() const {
    return UnaryExpressionType::Not;
}
