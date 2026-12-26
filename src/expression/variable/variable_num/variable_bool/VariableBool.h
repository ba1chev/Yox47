#pragma once

#include "src/expression/variable/variable_num/VariableNumBase.hpp"
#include "src/expression/variable/variable_num/VariableNumType.h"


class VariableBool: public VariableNumBase<bool> {
public:
    VariableBool(const std::string& variableName,
        const bool variableValue);
    
    void printMethod() const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
    VariableNumType getVariableNumType() const override;
};