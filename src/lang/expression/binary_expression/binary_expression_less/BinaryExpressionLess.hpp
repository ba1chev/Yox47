#pragma once

#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionLess: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionLess(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionLess<T>::BinaryExpressionLess(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, "<", right) {}

template <class T>
bool BinaryExpressionLess<T>::evaluate(SemanticCallStack& stack) const {
    return this->left->evaluate(stack) <
        this->right->evaluate(stack);
}

template <class T>
ExpressionBase<bool>* BinaryExpressionLess<T>::clone() const {
    return new BinaryExpressionLess<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionLess<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Less;
}
