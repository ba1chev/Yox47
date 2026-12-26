#pragma once

#include "src/expression/variable/variable_num/VariableNumBase.hpp"
#include "src/expression/variable/variable_num/VariableNumType.h"


class VariableInt: public VariableNumBase<int> {
public:
    VariableInt(const std::string& variableName,
        const int variableValue);
    
    void printMethod() const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
    VariableNumType getVariableNumType() const override;
};