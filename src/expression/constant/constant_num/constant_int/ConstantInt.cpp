#include <iostream>

#include "src/expression/constant/constant_num/constant_int/ConstantInt.h"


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
