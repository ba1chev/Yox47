#pragma once

#include <stdexcept>

#include "src/lang/semantic/semantic_variable/CastNumber.hpp"
#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionDivision: public BinaryExpressionBase<T> {
public:
    BinaryExpressionDivision(ExpressionBase<T>* left,
        ExpressionBase<T>* right);
  
    T evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<T>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionDivision<T>::BinaryExpressionDivision(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T>(left, "/", right) {}

template <class T>
T BinaryExpressionDivision<T>::evaluate(SemanticCallStack& stack) const {
    const T leftValue = this->left->evaluate(stack);
    const T rightValue = this->right->evaluate(stack);
    if (!rightValue) {
        throw std::runtime_error("Cannot divide by zero");
    }
    return castNumber<T>(BiggerNumber<T>(leftValue) / BiggerNumber<T>(rightValue));
}

template <class T>
ExpressionBase<T>* BinaryExpressionDivision<T>::clone() const {
    return new BinaryExpressionDivision<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionDivision<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Division;
}