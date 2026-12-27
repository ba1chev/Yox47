#pragma once

#include "src/expression/binary_expression/BinaryExpressionType.h"
#include "src/expression/binary_expression/BinaryExpressionBase.hpp"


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
    return this->left->evaluate(stack) - 
        this->right->evaluate(stack);
}

template <class T>
ExpressionBase<T>* BinaryExpressionSubtraction<T>::clone() const {
    return new BinaryExpressionSubtraction<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionSubtraction<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Subtraction;
}