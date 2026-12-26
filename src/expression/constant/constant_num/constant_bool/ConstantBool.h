#pragma once

#include "src/expression/constant/constant_num/ConstantNumBase.hpp"
#include "src/expression/constant/constant_num/ConstantNumType.h"


class ConstantBool: public ConstantNumBase<bool> {
public:
    ConstantBool(const bool constantValue);

    void printMethod() const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
