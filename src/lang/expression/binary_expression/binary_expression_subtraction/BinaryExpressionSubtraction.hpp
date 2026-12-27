#pragma once

#include "src/lang/semantic/semantic_variable/CastNumber.hpp"
#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionSubtraction: public BinaryExpressionBase<T> {
public:
    BinaryExpressionSubtraction(ExpressionBase<T>* left,
        ExpressionBase<T>* right);
  
    T evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<T>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionSubtraction<T>::BinaryExpressionSubtraction(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T>(left, "-", right) {}

template <class T>
T BinaryExpressionSubtraction<T>::evaluate(SemanticCallStack& stack) const {
    const T leftValue = this->left->evaluate(stack);
    const T rightValue = this->right->evaluate(stack);
    return castNumber<T>(BiggerNumber<T>(leftValue) - BiggerNumber<T>(rightValue));
}

template <class T>
ExpressionBase<T>* BinaryExpressionSubtraction<T>::clone() const {
    return new BinaryExpressionSubtraction<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionSubtraction<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Subtraction;
}