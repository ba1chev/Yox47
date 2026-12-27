#pragma once

#include <stdexcept>

#include "src/lang/semantic/semantic_variable/CastNumber.hpp"
#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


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
    const T leftValue = this->left->evaluate(stack);
    const T rightValue = this->right->evaluate(stack);
    if (!rightValue) {
        throw std::runtime_error("Cannot divide by zero");
    }
    return castNumber<T>(BiggerNumber<T>(leftValue) % BiggerNumber<T>(rightValue));
}

template <class T>
ExpressionBase<T>* BinaryExpressionModulo<T>::clone() const {
    return new BinaryExpressionModulo<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionModulo<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Modulo;
}
