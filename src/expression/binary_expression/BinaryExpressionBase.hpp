#pragma once

#include <string>
#include <stdexcept>

#include "src/expression/ExpressionType.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/binary_expression/BinaryExpressionType.h"


// T is the type of the operands
// R is the type of the result
template <class T, class R = T>
class BinaryExpressionBase: public ExpressionBase<R> {
protected:
    // the operands are not owned by the expression
    ExpressionBase<T>* left = nullptr;
    ExpressionBase<T>* right = nullptr;
    std::string binaryOperator;

public:
    BinaryExpressionBase(ExpressionBase<T>* left, 
        const std::string& binaryOperator, ExpressionBase<T>* right);

    void write(std::ostream& os) const override;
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
void BinaryExpressionBase<T, R>::write(std::ostream& os) const {
    os << "(" << *this->left << " " << this->binaryOperator << " " << *this->right << ")";
}

template <class T, class R>
ExpressionType BinaryExpressionBase<T, R>::getExpessionType() const {
    return ExpressionType::BinaryExpression;
}