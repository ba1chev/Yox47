#pragma once

#include <string>
#include <cstddef>

#include "src/compiler/CodeGenerator.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/variable/VariableType.h"
#include "src/semantic/semantic_variable/SemanticVariable.hpp"


template <class T>
class VariableBase: public ExpressionBase<T> {
protected:
    std::string variableName = "";
    // the place of the variable in the current function
    // the value itself lives in the call stack
    size_t variableIndex = 0;

public:
    VariableBase(const std::string& variableName,
        const size_t variableIndex);

    const std::string getVariableName() const;
    size_t getVariableIndex() const;
    // an element of an array is changed in another way
    virtual void setVariableValue(SemanticCallStack& stack, const T& variableValue);
    void compile(CodeGenerator& generator) const override;
    // storing the last calculated value in the variable
    virtual void compileAssignment(CodeGenerator& generator) const;
    ExpressionType getExpessionType() const override;
    virtual VariableType getVariableType() const = 0;
};

template <class T>
VariableBase<T>::VariableBase(const std::string& variableName,
    const size_t variableIndex):
        ExpressionBase<T>() {
    this->variableName = variableName;
    this->variableIndex = variableIndex;
}

template <class T>
ExpressionType VariableBase<T>::getExpessionType() const {
    return ExpressionType::Varibale;
}

template <class T>
const std::string VariableBase<T>::getVariableName() const {
    return this->variableName;
}

template <class T>
size_t VariableBase<T>::getVariableIndex() const {
    return this->variableIndex;
}

template <class T>
void VariableBase<T>::setVariableValue(SemanticCallStack& stack, const T& variableValue) {
    // throwing an error if the stored variable is of another type
    dynamic_cast<SemanticVariable<T>&>(
        stack.getVariable(this->variableIndex)).setValue(variableValue);
}

template <class T>
void VariableBase<T>::compile(CodeGenerator& generator) const {
    if (this->getVariableType() == VariableType::Array ||
        this->getVariableType() == VariableType::ArrayElement) {
        throw generator.createError("An array cannot be compiled yet");
    }
    if (this->getVariableType() == VariableType::Stream) {
        throw generator.createError("A stream variable cannot be compiled yet");
    }
    generator.loadVariable(this->variableIndex);
}

template <class T>
void VariableBase<T>::compileAssignment(CodeGenerator& generator) const {
    if (this->getVariableType() == VariableType::ArrayElement) {
        throw generator.createError("An array cannot be compiled yet");
    }
    generator.storeVariable(this->variableIndex);
}
