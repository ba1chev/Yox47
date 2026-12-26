#pragma once

#include "src/expression/binary_expression/BinaryExpressionBase.hpp"
#include "src/expression/binary_expression/BinaryExpressionType.h"


template <class T>
class BinaryExpressionGreaterEqual: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionGreaterEqual(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate() const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionGreaterEqual<T>::BinaryExpressionGreaterEqual(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, ">=", right) {}

template <class T>
bool BinaryExpressionGreaterEqual<T>::evaluate() const {
    return this->left->evaluate() >=
        this->right->evaluate();
}

template <class T>
ExpressionBase<bool>* BinaryExpressionGreaterEqual<T>::clone() const {
    return new BinaryExpressionGreaterEqual<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionGreaterEqual<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::GreaterEqual;
}
