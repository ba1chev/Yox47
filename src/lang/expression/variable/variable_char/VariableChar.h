#pragma once

#include "src/lang/expression/variable/VariableBase.hpp"


// avoiding circular includes between the variables
class VariableBool;
class VariableFloat;
class VariableInt;
class VariableSize;

class VariableChar: public VariableBase<char> {
public:
    VariableChar(const std::string& variableName,
        const size_t variableIndex);

    // casting to the other variable types
    operator VariableInt() const;
    operator VariableFloat() const;
    operator VariableBool() const;
    operator VariableSize() const;

    char evaluate(SemanticCallStack& stack) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    VariableType getVariableType() const override;
};