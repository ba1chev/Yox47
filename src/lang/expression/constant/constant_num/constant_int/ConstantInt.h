#pragma once

#include "src/lang/expression/constant/constant_num/ConstantNumType.h"
#include "src/lang/expression/constant/constant_num/ConstantNumBase.hpp"


// avoiding circular includes between the constants
class ConstantBool;
class ConstantChar;
class ConstantFloat;
class ConstantSize;

class ConstantInt: public ConstantNumBase<int> {
public:
    ConstantInt(const int constantValue);

    // casting to the other constant types
    operator ConstantFloat() const;
    operator ConstantBool() const;
    operator ConstantChar() const;
    operator ConstantSize() const;

    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
