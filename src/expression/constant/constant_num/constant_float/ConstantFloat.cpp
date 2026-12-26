#include <iostream>

#include "src/expression/constant/constant_num/constant_float/ConstantFloat.h"


ConstantFloat::ConstantFloat(const float constantValue):
    ConstantNumBase(constantValue) {}

void ConstantFloat::printMethod() const {
    std::cout << "[CONST_FLOAT][VALUE=" << this->constantValue << "]" << std::endl;
}

ExpressionBase<float>* ConstantFloat::clone() const {
    return new ConstantFloat(*this);
}

ConstantNumType ConstantFloat::getConstantNumType() const {
    return ConstantNumType::Float;
}
