#include "src/lang/expression/variable/variable_char/VariableChar.h"
#include "src/lang/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/lang/expression/variable/variable_num/variable_size/VariableSize.h"
#include "src/lang/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/lang/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableSize::VariableSize(const std::string& variableName,
    const size_t variableIndex): VariableNumBase(variableName, variableIndex) {}
    
void VariableSize::write(std::ostream& os) const {
    os << "[SIZE][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

ExpressionBase<size_t>* VariableSize::clone() const {
    return new VariableSize(*this);
}

VariableType VariableSize::getVariableType() const {
    return VariableType::Num;
}

VariableNumType VariableSize::getVariableNumType() const {
    return VariableNumType::Size;
}

VariableSize::operator VariableInt() const {
    return VariableInt(this->variableName, this->variableIndex);
}

VariableSize::operator VariableFloat() const {
    return VariableFloat(this->variableName, this->variableIndex);
}

VariableSize::operator VariableBool() const {
    return VariableBool(this->variableName, this->variableIndex);
}

VariableSize::operator VariableChar() const {
    return VariableChar(this->variableName, this->variableIndex);
}
