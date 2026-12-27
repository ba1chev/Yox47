#pragma once

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionType.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/constant/ConstantType.h"


template <class T>
class ConstantBase: public ExpressionBase<T> {
protected:
    // the value cannot be changed after the creation
    const T constantValue;

public:
    ConstantBase(const T& constantValue);

    const T& getConstantValue() const;
    void compile(CodeGenerator& generator) const override;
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

template <class T>
void ConstantBase<T>::compile(CodeGenerator& generator) const {
    generator.loadNumber(getValueType<T>(), getNumberBits<T>(this->constantValue));
}
