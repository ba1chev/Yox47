#include "src/lang/expression/constant/constant_char/ConstantChar.h"
#include "src/lang/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/lang/expression/constant/constant_num/constant_size/ConstantSize.h"
#include "src/lang/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/lang/expression/constant/constant_num/constant_float/ConstantFloat.h"


ConstantFloat::ConstantFloat(const float constantValue):
    ConstantNumBase(constantValue) {}

void ConstantFloat::write(std::ostream& os) const {
    os << "[CONST_FLOAT][VALUE=" << this->constantValue << "]";
}

ExpressionBase<float>* ConstantFloat::clone() const {
    return new ConstantFloat(*this);
}

ConstantNumType ConstantFloat::getConstantNumType() const {
    return ConstantNumType::Float;
}

ConstantFloat::operator ConstantInt() const {
    return ConstantInt(int(this->constantValue));
}

ConstantFloat::operator ConstantBool() const {
    return ConstantBool(bool(this->constantValue));
}

ConstantFloat::operator ConstantChar() const {
    return ConstantChar(char(this->constantValue));
}

ConstantFloat::operator ConstantSize() const {
    return ConstantSize(size_t(this->constantValue));
}
