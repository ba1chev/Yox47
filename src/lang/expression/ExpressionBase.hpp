#pragma once

#include <iostream>
#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionType.h"
#include "src/lang/semantic/SemanticCallStack.h"


// T is the type of the evaluated value
template <class T>
class ExpressionBase {
public:
    // every expression describes itself, used by operator <<
    virtual void write(std::ostream& os) const = 0;
    // most expressions have nowhere to keep the read value
    // so this is an error by default, used by operator >>
    virtual void read(std::istream& is);
    virtual ExpressionType getExpessionType() const = 0;
    virtual ExpressionBase* clone() const = 0;
    // calculating the value of the whole expression
    virtual T evaluate(SemanticCallStack& stack) const = 0;
    // writing assembly which calculates the same value
    // an error by default because an opened file is not in the source code
    virtual void compile(CodeGenerator& generator) const;
    virtual ~ExpressionBase() = default;

    template <class V>
    friend std::ostream& operator << (std::ostream& os, const ExpressionBase<V>& expression);
    template <class V>
    friend std::istream& operator >> (std::istream& is, ExpressionBase<V>& expression);
};

template <class T>
void ExpressionBase<T>::read(std::istream& is) {
    throw std::runtime_error("Cannot read into this expression");
}

template <class T>
void ExpressionBase<T>::compile(CodeGenerator& generator) const {
    throw generator.createError("This expression cannot be compiled");
}

template <class V>
std::ostream& operator << (std::ostream& os, const ExpressionBase<V>& expression) {
    expression.write(os);
    return os;
}

template <class V>
std::istream& operator >> (std::istream& is, ExpressionBase<V>& expression) {
    expression.read(is);
    return is;
}
