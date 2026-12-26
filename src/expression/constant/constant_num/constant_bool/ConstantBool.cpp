#include <iostream>

#include "src/expression/constant/constant_num/constant_bool/ConstantBool.h"


ConstantBool::ConstantBool(const bool constantValue):
    ConstantNumBase(constantValue) {}

void ConstantBool::printMethod() const {
    std::cout << "[CONST_BOOL][VALUE=" << (this->constantValue ? "true" : "false") << "]" << std::endl;
}

ExpressionBase<bool>* ConstantBool::clone() const {
    return new ConstantBool(*this);
}

ConstantNumType ConstantBool::getConstantNumType() const {
    return ConstantNumType::Bool;
}
