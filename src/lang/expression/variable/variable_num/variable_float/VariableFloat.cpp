#include "src/lang/expression/variable/variable_char/VariableChar.h"
#include "src/lang/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/lang/expression/variable/variable_num/variable_size/VariableSize.h"
#include "src/lang/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/lang/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableFloat::VariableFloat(const std::string& variableName,
    const size_t variableIndex): VariableNumBase(variableName, variableIndex) {}
    
void VariableFloat::write(std::ostream& os) const {
    os << "[FLOAT][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

ExpressionBase<float>* VariableFloat::clone() const {
    return new VariableFloat(*this);
}

VariableType VariableFloat::getVariableType() const {
    return VariableType::Num;
}

VariableNumType VariableFloat::getVariableNumType() const {
    return VariableNumType::Float;
}

VariableFloat::operator VariableInt() const {
    return VariableInt(this->variableName, this->variableIndex);
}

VariableFloat::operator VariableBool() const {
    return VariableBool(this->variableName, this->variableIndex);
}

VariableFloat::operator VariableChar() const {
    return VariableChar(this->variableName, this->variableIndex);
}

VariableFloat::operator VariableSize() const {
    return VariableSize(this->variableName, this->variableIndex);
}
