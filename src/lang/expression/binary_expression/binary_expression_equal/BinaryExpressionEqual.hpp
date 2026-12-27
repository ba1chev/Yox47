#pragma once

#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionEqual: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionEqual(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionEqual<T>::BinaryExpressionEqual(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, "==", right) {}

template <class T>
bool BinaryExpressionEqual<T>::evaluate(SemanticCallStack& stack) const {
    return this->left->evaluate(stack) ==
        this->right->evaluate(stack);
}

template <class T>
ExpressionBase<bool>* BinaryExpressionEqual<T>::clone() const {
    return new BinaryExpressionEqual<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionEqual<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Equal;
}
