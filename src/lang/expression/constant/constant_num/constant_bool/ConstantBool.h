#pragma once

#include "src/lang/expression/constant/constant_num/ConstantNumType.h"
#include "src/lang/expression/constant/constant_num/ConstantNumBase.hpp"


// avoiding circular includes between the constants
class ConstantChar;
class ConstantFloat;
class ConstantInt;
class ConstantSize;

class ConstantBool: public ConstantNumBase<bool> {
public:
    ConstantBool(const bool constantValue);

    // casting to the other constant types
    operator ConstantInt() const;
    operator ConstantFloat() const;
    operator ConstantChar() const;
    operator ConstantSize() const;

    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
