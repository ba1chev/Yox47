#pragma once

#include "src/lang/expression/variable/variable_num/VariableNumType.h"
#include "src/lang/expression/variable/variable_num/VariableNumBase.hpp"


// avoiding circular includes between the variables
class VariableBool;
class VariableChar;
class VariableFloat;
class VariableInt;

class VariableSize: public VariableNumBase<size_t> {
public:
    VariableSize(const std::string& variableName,
        const size_t variableIndex);
    
    // casting to the other variable types
    operator VariableInt() const;
    operator VariableFloat() const;
    operator VariableBool() const;
    operator VariableChar() const;

    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
    VariableNumType getVariableNumType() const override;
};
