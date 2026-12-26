#pragma once

#include "src/expression/constant/constant_num/ConstantNumType.h"
#include "src/expression/constant/constant_num/ConstantNumBase.hpp"


class ConstantInt: public ConstantNumBase<int> {
public:
    ConstantInt(const int constantValue);

    void printMethod() const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
