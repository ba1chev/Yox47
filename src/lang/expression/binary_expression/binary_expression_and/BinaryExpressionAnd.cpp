#include "src/lang/expression/binary_expression/binary_expression_and/BinaryExpressionAnd.h"


BinaryExpressionAnd::BinaryExpressionAnd(ExpressionBase<bool>* left,
    ExpressionBase<bool>* right):
        BinaryExpressionBase<bool>(left, "&&", right) {}

bool BinaryExpressionAnd::evaluate(SemanticCallStack& stack) const {
    // the right side is not evaluated if the left one is false
    return this->left->evaluate(stack) && this->right->evaluate(stack);
}

ExpressionBase<bool>* BinaryExpressionAnd::clone() const {
    return new BinaryExpressionAnd(*this);
}

BinaryExpressionType BinaryExpressionAnd::getBinaryExpressionType() const {
    return BinaryExpressionType::And;
}
