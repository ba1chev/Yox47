#pragma once

#include "src/lang/expression/constant/constant_num/ConstantNumType.h"
#include "src/lang/expression/constant/constant_num/ConstantNumBase.hpp"


// avoiding circular includes between the constants
class ConstantBool;
class ConstantChar;
class ConstantInt;
class ConstantSize;

class ConstantFloat: public ConstantNumBase<float> {
public:
    ConstantFloat(const float constantValue);

    // casting to the other constant types
    operator ConstantInt() const;
    operator ConstantBool() const;
    operator ConstantChar() const;
    operator ConstantSize() const;

    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
