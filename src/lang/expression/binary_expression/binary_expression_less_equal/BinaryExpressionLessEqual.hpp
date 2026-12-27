#pragma once

#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


template <class T>
class BinaryExpressionLessEqual: public BinaryExpressionBase<T, bool> {
public:
    BinaryExpressionLessEqual(ExpressionBase<T>* left,
        ExpressionBase<T>* right);

    bool evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};

template <class T>
BinaryExpressionLessEqual<T>::BinaryExpressionLessEqual(ExpressionBase<T>* left,
    ExpressionBase<T>* right):
        BinaryExpressionBase<T, bool>(left, "<=", right) {}

template <class T>
bool BinaryExpressionLessEqual<T>::evaluate(SemanticCallStack& stack) const {
    return this->left->evaluate(stack) <=
        this->right->evaluate(stack);
}

template <class T>
ExpressionBase<bool>* BinaryExpressionLessEqual<T>::clone() const {
    return new BinaryExpressionLessEqual<T>(*this);
}

template <class T>
BinaryExpressionType BinaryExpressionLessEqual<T>::getBinaryExpressionType() const {
    return BinaryExpressionType::LessEqual;
}
