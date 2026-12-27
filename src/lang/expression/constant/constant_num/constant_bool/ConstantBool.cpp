#include "src/lang/expression/constant/constant_char/ConstantChar.h"
#include "src/lang/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/lang/expression/constant/constant_num/constant_size/ConstantSize.h"
#include "src/lang/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/lang/expression/constant/constant_num/constant_float/ConstantFloat.h"


ConstantBool::ConstantBool(const bool constantValue):
    ConstantNumBase(constantValue) {}

void ConstantBool::write(std::ostream& os) const {
    if (this->constantValue) {
        os << "[CONST_BOOL][VALUE=true]";
    } else {
        os << "[CONST_BOOL][VALUE=false]";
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

ConstantBool::operator ConstantSize() const {
    return ConstantSize(size_t(this->constantValue));
}
