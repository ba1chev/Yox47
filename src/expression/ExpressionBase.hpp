#pragma once

#include "src/expression/ExpressionType.h"


// T is the type of the evaluated value
template <class T>
class ExpressionBase {
public:
    virtual void printMethod() const = 0;
    virtual ExpressionType getExpessionType() const = 0;
    virtual ExpressionBase* clone() const = 0;
    // calculating the value of the whole expression
    virtual T evaluate() const = 0;
    virtual ~ExpressionBase() = default;
};