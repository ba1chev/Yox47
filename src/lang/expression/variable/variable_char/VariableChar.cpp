#include "src/lang/expression/variable/variable_char/VariableChar.h"
#include "src/lang/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/lang/expression/variable/variable_num/variable_size/VariableSize.h"
#include "src/lang/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/lang/expression/variable/variable_num/variable_float/VariableFloat.h"


VariableChar::VariableChar(const std::string& variableName,
    const size_t variableIndex): VariableBase<char>(variableName, variableIndex) {}

void VariableChar::write(std::ostream& os) const {
    os << "[CHAR][NAME=" << this->variableName << "]";
    os << "[INDEX=" << this->variableIndex << "]";
}

char VariableChar::evaluate(SemanticCallStack& stack) const {
    return (char)stack.getVariable(this->variableIndex);
}

ExpressionBase<char>* VariableChar::clone() const {
    return new VariableChar(*this);
}

VariableType VariableChar::getVariableType() const {
    return VariableType::Char;
}

VariableChar::operator VariableInt() const {
    return VariableInt(this->variableName, this->variableIndex);
}

VariableChar::operator VariableFloat() const {
    return VariableFloat(this->variableName, this->variableIndex);
}

VariableChar::operator VariableBool() const {
    return VariableBool(this->variableName, this->variableIndex);
}

VariableChar::operator VariableSize() const {
    return VariableSize(this->variableName, this->variableIndex);
}
