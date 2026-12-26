#pragma once

#include "src/expression/variable/VariableBase.hpp"


class VariableBool;
class VariableFloat;
class VariableInt;

class VariableChar: public VariableBase<char> {
public:
    VariableChar(const std::string& variableName,
        const char& variableValue);

    operator VariableInt() const;
    operator VariableFloat() const;
    operator VariableBool() const;

    char evaluate() const override;
    void printMethod() const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
};