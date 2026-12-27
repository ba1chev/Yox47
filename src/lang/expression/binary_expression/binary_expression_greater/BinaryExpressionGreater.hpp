#pragma once

#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionGreater: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionGreater(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionGreater<T>::BinaryExpressionGreater(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, ">", right) {}

template <class T>
bool BinaryExpressionGreater<T>::evaluate(SemanticCallStack& stack) const {
    return this->left->evaluate(stack) >
        this->right->evaluate(stack);
}

template <class T>
ExpressionBase<bool>* BinaryExpressionGreater<T>::clone() const {
    return new BinaryExpressionGreater<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionGreater<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::Greater;
}
