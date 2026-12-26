#pragma once

#include "src/expression/constant/ConstantBase.hpp"
#include "src/expression/constant/ConstantType.h"


class ConstantChar: public ConstantBase<char> {
public:
    ConstantChar(const char constantValue);

    char evaluate() const override;
    void printMethod() const override;
    ExpressionBase* clone() const override;
    ConstantType getConstantType() const override;
};
