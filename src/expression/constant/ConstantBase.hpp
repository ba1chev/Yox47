#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/expression/ExpressionType.h"
#include "src/expression/constant/ConstantType.h"


template <class T>
class ConstantBase: public ExpressionBase<T> {
public:
    ExpressionType getExpessionType() const override;
    virtual ConstantType getConstantType() const = 0;
};

template <class T>
ExpressionType ConstantBase<T>::getExpessionType() const {
    return ExpressionType::Constant;
}
