#include <iostream>

#include "src/expression/constant/constant_char/ConstantChar.h"


ConstantChar::ConstantChar(const char constantValue):
    ConstantBase(constantValue) {}

char ConstantChar::evaluate(SemanticCallStack& stack) const {
    return this->constantValue;
}

void ConstantChar::printMethod() const {
    std::cout << "[CONST_CHAR][VALUE=" << this->constantValue << "]" << std::endl;
}

ExpressionBase<char>* ConstantChar::clone() const {
    return new ConstantChar(*this);
}

ConstantType ConstantChar::getConstantType() const {
    return ConstantType::Char;
}
