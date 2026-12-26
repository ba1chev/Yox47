#pragma once

#include "src/expression/binary_expression/BinaryExpressionType.h"
#include "src/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionAddition: public BinaryExpressionBase<T> {
public:
    BinaryExpressionAddition(ExpressionBase<T>* left,
        ExpressionBase<T>* right);
  
    T evaluate() const override;
    ExpressionBase<T>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionAddition<T>::BinaryExpressionAddition(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T>(left, "+", right) {}

template <class T>
T BinaryExpressionAddition<T>::evaluate() const {
    return this->left->evaluate() + 
        this->right->evaluate();
}

template <class T>
ExpressionBase<T>* BinaryExpressionAddition<T>::clone() const {
    return new BinaryExpressionAddition<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionAddition<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Addition;
}