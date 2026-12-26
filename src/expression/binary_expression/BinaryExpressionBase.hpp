#pragma once

#include <stdexcept>
#include <string>

#include "src/expression/ExpressionBase.hpp"
#include "src/expression/ExpressionType.h"
#include "src/expression/binary_expression/BinaryExpressionType.h"


template <class T, class R = T>
class BinaryExpressionBase: public ExpressionBase<R> {
protected:
    ExpressionBase<T>* left = nullptr;
    ExpressionBase<T>* right = nullptr;
    std::string binaryOperator;

public:
    BinaryExpressionBase(ExpressionBase<T>* left, 
        const std::string& binaryOperator, ExpressionBase<T>* right);

    void printMethod() const override;
    ExpressionType getExpessionType() const override;
    virtual BinaryExpressionType getBinaryExpressionType() const = 0;
};

template <class T, class R>
BinaryExpressionBase<T, R>::BinaryExpressionBase(ExpressionBase<T>* left, 
    const std::string& binaryOperator, ExpressionBase<T>* right):
        ExpressionBase<R>() {
    if (!left || !right) {
        throw std::runtime_error("Nullptr detected");
    }
    this->left = left;
    this->right = right;
    this->binaryOperator = binaryOperator;
}

template <class T, class R>
void BinaryExpressionBase<T, R>::printMethod() const {
    this->left->printMethod();
    this->right->printMethod();
}

template <class T, class R>
ExpressionType BinaryExpressionBase<T, R>::getExpessionType() const {
    return ExpressionType::BinaryExpression;
}