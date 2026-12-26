#pragma once

#include "string"

#include "src/expression/ExpressionBase.h"
#include "src/expression/variable/VariableType.h"


class VariableBase: public ExpressionBase {
protected:
    std::string variableName = "";

public:
    VariableBase(const std::string& variableName);

    const std::string getVariableName() const;
    ExpressionType getExpessionType() const override;
    virtual VariableType getVariableType() const = 0;
};