#include "src/lang/expression/variable/variable_char/VariableChar.h"
#include "src/lang/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/lang/expression/variable/variable_num/variable_size/VariableSize.h"
#include "src/lang/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/lang/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableInt::VariableInt(const std::string& variableName,
    const size_t variableIndex): VariableNumBase(variableName, variableIndex) {}
    
void VariableInt::write(std::ostream& os) const {
    os << "[INT][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

ExpressionBase<int>* VariableInt::clone() const {
    return new VariableInt(*this);
}

VariableType VariableInt::getVariableType() const {
    return VariableType::Num;
}

VariableNumType VariableInt::getVariableNumType() const {
    return VariableNumType::Int;
}

VariableInt::operator VariableFloat() const {
    return VariableFloat(this->variableName, this->variableIndex);
}

VariableInt::operator VariableBool() const {
    return VariableBool(this->variableName, this->variableIndex);
}

VariableInt::operator VariableChar() const {
    return VariableChar(this->variableName, this->variableIndex);
}

VariableInt::operator VariableSize() const {
    return VariableSize(this->variableName, this->variableIndex);
}
