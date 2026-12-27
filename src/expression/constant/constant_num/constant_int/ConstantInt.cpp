#include <iostream>

#include "src/expression/constant/constant_char/ConstantChar.h"
#include "src/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/expression/constant/constant_num/constant_float/ConstantFloat.h"


ConstantInt::ConstantInt(const int constantValue):
    ConstantNumBase(constantValue) {}

void ConstantInt::printMethod() const {
    std::cout << "[CONST_INT][VALUE=" << this->constantValue << "]" << std::endl;
}

ExpressionBase<int>* ConstantInt::clone() const {
    return new ConstantInt(*this);
}

ConstantNumType ConstantInt::getConstantNumType() const {
    return ConstantNumType::Int;
}

ConstantInt::operator ConstantFloat() const {
    return ConstantFloat(float(this->constantValue));
}

ConstantInt::operator ConstantBool() const {
    return ConstantBool(bool(this->constantValue));
}

ConstantInt::operator ConstantChar() const {
    return ConstantChar(char(this->constantValue));
}
