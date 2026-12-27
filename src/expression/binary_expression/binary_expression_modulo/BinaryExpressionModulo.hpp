#pragma once

#include <stdexcept>

#include "src/expression/binary_expression/BinaryExpressionType.h"
#include "src/expression/binary_expression/BinaryExpressionBase.hpp"


// the remainder, works only with whole numbers
template <class T>
class BinaryExpressionModulo: public BinaryExpressionBase<T> {
public:
    BinaryExpressionModulo(ExpressionBase<T>* left,
        ExpressionBase<T>* right);
  
    T evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<T>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionModulo<T>::BinaryExpressionModulo(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T>(left, "%", right) {}

template <class T>
T BinaryExpressionModulo<T>::evaluate(SemanticCallStack& stack) const {
    // evaluating the right side first
    // so it can be checked for zero
    const T rightValue = this->right->evaluate(stack);
    if (!rightValue) {
        throw std::runtime_error("Cannot divide by zero");
    }
    return this->left->evaluate(stack) % rightValue;
}

template <class T>
ExpressionBase<T>* BinaryExpressionModulo<T>::clone() const {
    return new BinaryExpressionModulo<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionModulo<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Modulo;
}
