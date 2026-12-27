#pragma once

#include "src/lang/expression/constant/ConstantType.h"
#include "src/lang/expression/constant/ConstantBase.hpp"


// avoiding circular includes between the constants
class ConstantBool;
class ConstantFloat;
class ConstantInt;
class ConstantSize;

class ConstantChar: public ConstantBase<char> {
public:
    ConstantChar(const char constantValue);

    // casting to the other constant types
    operator ConstantInt() const;
    operator ConstantFloat() const;
    operator ConstantBool() const;
    operator ConstantSize() const;

    char evaluate(SemanticCallStack& stack) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ConstantType getConstantType() const override;
};
