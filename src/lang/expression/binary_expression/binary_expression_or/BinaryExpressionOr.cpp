#include "src/lang/expression/binary_expression/binary_expression_or/BinaryExpressionOr.h"


BinaryExpressionOr::BinaryExpressionOr(ExpressionBase<bool>* left,
    ExpressionBase<bool>* right):
        BinaryExpressionBase<bool>(left, "||", right) {}

bool BinaryExpressionOr::evaluate(SemanticCallStack& stack) const {
    // the right side is not evaluated if the left one is true
    return this->left->evaluate(stack) || this->right->evaluate(stack);
}

ExpressionBase<bool>* BinaryExpressionOr::clone() const {
    return new BinaryExpressionOr(*this);
}

BinaryExpressionType BinaryExpressionOr::getBinaryExpressionType() const {
    return BinaryExpressionType::Or;
}
