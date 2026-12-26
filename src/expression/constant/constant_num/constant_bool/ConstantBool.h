#pragma once

#include "src/expression/constant/constant_num/ConstantNumType.h"
#include "src/expression/constant/constant_num/ConstantNumBase.hpp"


class ConstantBool: public ConstantNumBase<bool> {
public:
    ConstantBool(const bool constantValue);

    void printMethod() const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
