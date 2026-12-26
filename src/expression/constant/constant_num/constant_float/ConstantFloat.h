#pragma once

#include "src/expression/constant/constant_num/ConstantNumType.h"
#include "src/expression/constant/constant_num/ConstantNumBase.hpp"


class ConstantFloat: public ConstantNumBase<float> {
public:
    ConstantFloat(const float constantValue);

    void printMethod() const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
