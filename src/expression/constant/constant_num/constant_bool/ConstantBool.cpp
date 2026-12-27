#include <iostream>

#include "src/expression/constant/constant_char/ConstantChar.h"
#include "src/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/expression/constant/constant_num/constant_float/ConstantFloat.h"


ConstantBool::ConstantBool(const bool constantValue):
    ConstantNumBase(constantValue) {}

void ConstantBool::printMethod() const {
    if (this->constantValue) {
        std::cout << "[CONST_BOOL][VALUE=true]" << std::endl;
    } else {
        std::cout << "[CONST_BOOL][VALUE=false]" << std::endl;
    }
}

ExpressionBase<bool>* ConstantBool::clone() const {
    return new ConstantBool(*this);
}

ConstantNumType ConstantBool::getConstantNumType() const {
    return ConstantNumType::Bool;
}

ConstantBool::operator ConstantInt() const {
    return ConstantInt(int(this->constantValue));
}

ConstantBool::operator ConstantFloat() const {
    return ConstantFloat(float(this->constantValue));
}

ConstantBool::operator ConstantChar() const {
    return ConstantChar(char(this->constantValue));
}
