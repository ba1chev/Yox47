#pragma once

#include "src/expression/binary_expression/BinaryExpressionBase.hpp"
#include "src/expression/binary_expression/BinaryExpressionType.h"


template <class T>
class BinaryExpressionLess: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionLess(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate() const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionLess<T>::BinaryExpressionLess(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, "<", right) {}

template <class T>
bool BinaryExpressionLess<T>::evaluate() const {
    return this->left->evaluate() <
        this->right->evaluate();
}

template <class T>
ExpressionBase<bool>* BinaryExpressionLess<T>::clone() const {
    return new BinaryExpressionLess<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionLess<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Less;
}
