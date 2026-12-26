#pragma once

#include "src/expression/constant/constant_num/ConstantNumBase.hpp"
#include "src/expression/constant/constant_num/ConstantNumType.h"


class ConstantFloat: public ConstantNumBase<float> {
public:
    ConstantFloat(const float constantValue);

    void printMethod() const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
