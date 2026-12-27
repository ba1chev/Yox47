#pragma once

#include <string>
#include <iostream>
#include <stdexcept>

#include "src/expression/ExpressionType.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/unary_expression/UnaryExpressionType.h"


// T is the type of the operand
// R is the type of the result
template <class T, class R = T>
class UnaryExpressionBase: public ExpressionBase<R> {
protected:
    // the operand is not owned by the expression
    ExpressionBase<T>* operand = nullptr;
    std::string unaryOperator;

public:
    UnaryExpressionBase(const std::string& unaryOperator,
        ExpressionBase<T>* operand);

    void printMethod() const override;
    ExpressionType getExpessionType() const override;
    virtual UnaryExpressionType getUnaryExpressionType() const = 0;
};

template <class T, class R>
UnaryExpressionBase<T, R>::UnaryExpressionBase(const std::string& unaryOperator,
    ExpressionBase<T>* operand):
        ExpressionBase<R>() {
    if (!operand) {
        throw std::runtime_error("Nullptr detected");
    }
    this->operand = operand;
    this->unaryOperator = unaryOperator;
}

template <class T, class R>
void UnaryExpressionBase<T, R>::printMethod() const {
    std::cout << this->unaryOperator;
    this->operand->printMethod();
}

template <class T, class R>
ExpressionType UnaryExpressionBase<T, R>::getExpessionType() const {
    return ExpressionType::UnaryExpression;
}
