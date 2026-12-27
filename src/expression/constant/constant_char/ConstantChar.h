#pragma once

#include "src/expression/constant/ConstantType.h"
#include "src/expression/constant/ConstantBase.hpp"


class ConstantChar: public ConstantBase<char> {
public:
    ConstantChar(const char constantValue);

    char evaluate(SemanticCallStack& stack) const override;
    void printMethod() const override;
    ExpressionBase* clone() const override;
    ConstantType getConstantType() const override;
};
