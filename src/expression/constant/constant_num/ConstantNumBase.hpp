#pragma once

#include "src/expression/constant/ConstantBase.hpp"
#include "src/expression/constant/ConstantType.h"
#include "src/expression/constant/constant_num/ConstantNumType.h"


template <class T>
class ConstantNumBase: public ConstantBase<T> {
protected:
    const T constantValue;

public:
    ConstantNumBase(const T& constantValue);

    const T& getConstantValue() const;
    T evaluate() const override;
    ConstantType getConstantType() const override;
    virtual ConstantNumType getConstantNumType() const = 0;
};

template <class T>
ConstantNumBase<T>::ConstantNumBase(const T& constantValue):
    ConstantBase<T>(), constantValue(constantValue) {}

template <class T>
const T& ConstantNumBase<T>::getConstantValue() const {
    return this->constantValue;
}

template <class T>
T ConstantNumBase<T>::evaluate() const {
    return this->constantValue;
}

template <class T>
ConstantType ConstantNumBase<T>::getConstantType() const {
    return ConstantType::Num;
}
