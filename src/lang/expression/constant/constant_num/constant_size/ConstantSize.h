#pragma once

#include "src/lang/expression/constant/constant_num/ConstantNumType.h"
#include "src/lang/expression/constant/constant_num/ConstantNumBase.hpp"


// avoiding circular includes between the constants
class ConstantBool;
class ConstantChar;
class ConstantFloat;
class ConstantInt;

class ConstantSize: public ConstantNumBase<size_t> {
public:
    ConstantSize(const size_t constantValue);

    // casting to the other constant types
    operator ConstantInt() const;
    operator ConstantFloat() const;
    operator ConstantBool() const;
    operator ConstantChar() const;

    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ConstantNumType getConstantNumType() const override;
};
