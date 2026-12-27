#pragma once

#include "src/expression/binary_expression/BinaryExpressionType.h"
#include "src/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionMultiplication: public BinaryExpressionBase<T> {
public:
    BinaryExpressionMultiplication(ExpressionBase<T>* left,
        ExpressionBase<T>* right);
  
    T evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<T>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionMultiplication<T>::BinaryExpressionMultiplication(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T>(left, "*", right) {}

template <class T>
T BinaryExpressionMultiplication<T>::evaluate(SemanticCallStack& stack) const {
    return this->left->evaluate(stack) * 
        this->right->evaluate(stack);
}

template <class T>
ExpressionBase<T>* BinaryExpressionMultiplication<T>::clone() const {
    return new BinaryExpressionMultiplication<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionMultiplication<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Multiplication;
}