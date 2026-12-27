#pragma once

#include "src/lang/expression/binary_expression/BinaryExpressionType.h"
#include "src/lang/expression/binary_expression/BinaryExpressionBase.hpp"


class BinaryExpressionAnd: public BinaryExpressionBase<bool> {
public:
    BinaryExpressionAnd(ExpressionBase<bool>* left,
        ExpressionBase<bool>* right);

    bool evaluate(SemanticCallStack& stack) const override;
    ExpressionBase<bool>* clone() const override;
    BinaryExpressionType getBinaryExpressionType() const override;
};
