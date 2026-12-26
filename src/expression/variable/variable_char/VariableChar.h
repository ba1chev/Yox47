#pragma once

#include "src/expression/variable/VariableBase.hpp"


class VariableChar: public VariableBase<char> {
public:
    VariableChar(const std::string& variableName,
        const char& variableValue);

    char evaluate() const override;
    void printMethod() const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
};