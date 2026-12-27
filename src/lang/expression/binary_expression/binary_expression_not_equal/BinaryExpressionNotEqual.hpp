#pragma once

#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionNotEqual: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionNotEqual(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionNotEqual<T>::BinaryExpressionNotEqual(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, "!=", right) {}

template <class T>
bool BinaryExpressionNotEqual<T>::evaluate(SemanticCallStack& stack) const {
    return this->left->evaluate(stack) !=
        this->right->evaluate(stack);
}

template <class T>
ExpressionBase<bool>* BinaryExpressionNotEqual<T>::clone() const {
    return new BinaryExpressionNotEqual<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionNotEqual<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::NotEqual;
}
