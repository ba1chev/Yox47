#include "src/lang/expression/constant/constant_char/ConstantChar.h"
#include "src/lang/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/lang/expression/constant/constant_num/constant_size/ConstantSize.h"
#include "src/lang/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/lang/expression/constant/constant_num/constant_float/ConstantFloat.h"


ConstantChar::ConstantChar(const char constantValue):
    ConstantBase(constantValue) {}

char ConstantChar::evaluate(SemanticCallStack& stack) const {
    return this->constantValue;
}

void ConstantChar::write(std::ostream& os) const {
    os << "[CONST_CHAR][VALUE=" << this->constantValue << "]";
}

ExpressionBase<char>* ConstantChar::clone() const {
    return new ConstantChar(*this);
}

ConstantType ConstantChar::getConstantType() const {
    return ConstantType::Char;
}

ConstantChar::operator ConstantInt() const {
    return ConstantInt(int(this->constantValue));
}

ConstantChar::operator ConstantFloat() const {
    return ConstantFloat(float(this->constantValue));
}

ConstantChar::operator ConstantBool() const {
    return ConstantBool(bool(this->constantValue));
}

ConstantChar::operator ConstantSize() const {
    return ConstantSize(size_t(this->constantValue));
}
