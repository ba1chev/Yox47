#pragma once

#include "src/expression/variable/variable_num/VariableNumBase.hpp"
#include "src/expression/variable/variable_num/VariableNumType.h"


class VariableFloat: public VariableNumBase<float> {
public:
    VariableFloat(const std::string& variableName,
        const float variableValue);
    
    void printMethod() const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
    VariableNumType getVariableNumType() const override;
};