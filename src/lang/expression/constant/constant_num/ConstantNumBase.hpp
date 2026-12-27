#pragma once

#include "src/lang/expression/constant/ConstantType.h"
#include "src/lang/expression/constant/ConstantBase.hpp"
#include "src/lang/expression/constant/constant_num/ConstantNumType.h"


template <class T>
class ConstantNumBase: public ConstantBase<T> {
public:
    ConstantNumBase(const T& constantValue);

    T evaluate(SemanticCallStack& stack) const override;
    ConstantType getConstantType() const override;
    virtual ConstantNumType getConstantNumType() const = 0;
};

template <class T>
ConstantNumBase<T>::ConstantNumBase(const T& constantValue):
    ConstantBase<T>(constantValue) {}

template <class T>
T ConstantNumBase<T>::evaluate(SemanticCallStack& stack) const {
    return this->constantValue;
}

template <class T>
ConstantType ConstantNumBase<T>::getConstantType() const {
    return ConstantType::Num;
}
