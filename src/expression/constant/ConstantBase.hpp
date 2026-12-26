#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/expression/ExpressionType.h"
#include "src/expression/constant/ConstantType.h"


template <class T>
class ConstantBase: public ExpressionBase<T> {
protected:
    const T constantValue;

public:
    ConstantBase(const T& constantValue);

    const T& getConstantValue() const;
    ExpressionType getExpessionType() const override;
    virtual ConstantType getConstantType() const = 0;
};

template <class T>
ConstantBase<T>::ConstantBase(const T& constantValue):
    ExpressionBase<T>(), constantValue(constantValue) {}

template <class T>
const T& ConstantBase<T>::getConstantValue() const {
    return this->constantValue;
}

template <class T>
ExpressionType ConstantBase<T>::getExpessionType() const {
    return ExpressionType::Constant;
}
