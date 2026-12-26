#pragma once

#include <stdexcept>
#include <string>

#include "src/expression/ExpressionType.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/binary_expression/BinaryExpressionType.h"


template <class T>
class BinaryExpressionBase: public ExpressionBase<T> {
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

template <class T>
BinaryExpressionBase<T>::BinaryExpressionBase(ExpressionBase<T>* left, 
    const std::string& binaryOperator, ExpressionBase<T>* right):
        ExpressionBase<T>() {
    if (!left || !right) {
        throw std::runtime_error("Nullptr detected");
    }
    this->left = left;
    this->right = right;
    this->binaryOperator = binaryOperator;
}

template <class T>
void BinaryExpressionBase<T>::printMethod() const {
    this->left->printMethod();
    this->right->printMethod();
}

template <class T>
ExpressionType BinaryExpressionBase<T>::getExpessionType() const {
    return ExpressionType::BinaryExpression;
}