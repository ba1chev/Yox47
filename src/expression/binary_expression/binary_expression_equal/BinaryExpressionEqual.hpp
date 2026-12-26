#pragma once

#include "src/expression/binary_expression/BinaryExpressionBase.hpp"
#include "src/expression/binary_expression/BinaryExpressionType.h"


template <class T>
class BinaryExpressionEqual: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionEqual(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate() const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionEqual<T>::BinaryExpressionEqual(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, "==", right) {}

template <class T>
bool BinaryExpressionEqual<T>::evaluate() const {
    return this->left->evaluate() ==
        this->right->evaluate();
}

template <class T>
ExpressionBase<bool>* BinaryExpressionEqual<T>::clone() const {
    return new BinaryExpressionEqual<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionEqual<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Equal;
}
