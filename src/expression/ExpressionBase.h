#pragma once

#include "src/expression/ExpressionType.h"


class ExpressionBase {
public:
    virtual void printMethod() const = 0;
    virtual ExpressionType getExpessionType() const = 0;
    virtual ExpressionBase* clone() const = 0;
    virtual ~ExpressionBase() = default;
};