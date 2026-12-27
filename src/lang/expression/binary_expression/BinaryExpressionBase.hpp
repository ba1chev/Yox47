#pragma once

#include <string>
#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionType.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/binary_expression/BinaryExpressionType.h"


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
    void compile(CodeGenerator& generator) const override;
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

template <class T, class R>
void BinaryExpressionBase<T, R>::compile(CodeGenerator& generator) const {
    const BinaryExpressionType type = this->getBinaryExpressionType();
    this->left->compile(generator);
    if (type == BinaryExpressionType::And || type == BinaryExpressionType::Or) {
        // the right side is skipped if the left one is enough
        const std::string endLabel = generator.createLabel();
        if (type == BinaryExpressionType::And) {
            generator.jumpIfFalse(endLabel);
        } else {
            generator.jumpIfTrue(endLabel);
        }
        this->right->compile(generator);
        generator.placeLabel(endLabel);
        return;
    }
    generator.push();
    this->right->compile(generator);
    generator.pop();
    generator.calculate(type, getValueType<T>());
}
