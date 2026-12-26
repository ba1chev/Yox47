#pragma once

#include "src/expression/unary_expression/UnaryExpressionBase.hpp"
#include "src/expression/unary_expression/UnaryExpressionType.h"


template <class T>
class UnaryExpressionNot: public UnaryExpressionBase<T, bool> {
public:
    UnaryExpressionNot(ExpressionBase<T>* operand);

    bool evaluate() const override;
    ExpressionBase<bool>* clone() const override;
    UnaryExpressionType getUnaryExpressionType() const override;
};

template <class T>
UnaryExpressionNot<T>::UnaryExpressionNot(ExpressionBase<T>* operand):
    UnaryExpressionBase<T, bool>("!", operand) {}

template <class T>
bool UnaryExpressionNot<T>::evaluate() const {
    return !this->operand->evaluate();
}

template <class T>
ExpressionBase<bool>* UnaryExpressionNot<T>::clone() const {
    return new UnaryExpressionNot<T>(*this);
}

template <class T>
UnaryExpressionType UnaryExpressionNot<T>::getUnaryExpressionType() const {
    return UnaryExpressionType::Not;
}
