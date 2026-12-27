#include "src/lang/expression/constant/constant_char/ConstantChar.h"
#include "src/lang/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/lang/expression/constant/constant_num/constant_size/ConstantSize.h"
#include "src/lang/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/lang/expression/constant/constant_num/constant_float/ConstantFloat.h"


ConstantSize::ConstantSize(const size_t constantValue):
    ConstantNumBase(constantValue) {}

void ConstantSize::write(std::ostream& os) const {
    os << "[CONST_SIZE][VALUE=" << this->constantValue << "]";
}

ExpressionBase<size_t>* ConstantSize::clone() const {
    return new ConstantSize(*this);
}

ConstantNumType ConstantSize::getConstantNumType() const {
    return ConstantNumType::Size;
}

ConstantSize::operator ConstantInt() const {
    return ConstantInt(int(this->constantValue));
}

ConstantSize::operator ConstantFloat() const {
    return ConstantFloat(float(this->constantValue));
}

ConstantSize::operator ConstantBool() const {
    return ConstantBool(bool(this->constantValue));
}

ConstantSize::operator ConstantChar() const {
    return ConstantChar(char(this->constantValue));
}
