#pragma once

#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/semantic/semantic_array/SemanticArray.hpp"
#include "src/lang/expression/variable/variable_array/VariableArray.h"


// array[index] is a variable which lives in the array
// T is the type of the elements
template <class T>
class VariableArrayElement: public VariableBase<T> {
private:
    VariableArray array;
    // not owned by the element
    ExpressionBase<size_t>* index = nullptr;

    SemanticArray<T>& getArray(SemanticCallStack& stack) const;

public:
    // the name and the index of the whole array in the stack
    // and then the index of the element in the array
    VariableArrayElement(const std::string& variableName,
        const size_t variableIndex, ExpressionBase<size_t>* index);

    T evaluate(SemanticCallStack& stack) const override;
    void setVariableValue(SemanticCallStack& stack, const T& variableValue) override;
    void compile(CodeGenerator& generator) const override;
    void compileAssignment(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase<T>* clone() const override;
    VariableType getVariableType() const override;
};

template <class T>
VariableArrayElement<T>::VariableArrayElement(const std::string& variableName,
    const size_t variableIndex, ExpressionBase<size_t>* index):
        VariableBase<T>(variableName, variableIndex), array(variableName, variableIndex) {
    if (!index) {
        throw std::runtime_error("Nullptr detected");
    }
    this->index = index;
}

template <class T>
SemanticArray<T>& VariableArrayElement<T>::getArray(SemanticCallStack& stack) const {
    // throwing an error if the array is of another type
    return dynamic_cast<SemanticArray<T>&>(*this->array.evaluate(stack));
}

template <class T>
T VariableArrayElement<T>::evaluate(SemanticCallStack& stack) const {
    return this->getArray(stack).getElement(this->index->evaluate(stack));
}

template <class T>
void VariableArrayElement<T>::setVariableValue(SemanticCallStack& stack, const T& variableValue) {
    this->getArray(stack).setElement(this->index->evaluate(stack), variableValue);
}

template <class T>
void VariableArrayElement<T>::write(std::ostream& os) const {
    os << this->array << "[" << *this->index << "]";
}

template <class T>
ExpressionBase<T>* VariableArrayElement<T>::clone() const {
    return new VariableArrayElement<T>(*this);
}

template <class T>
VariableType VariableArrayElement<T>::getVariableType() const {
    return VariableType::ArrayElement;
}

template <class T>
void VariableArrayElement<T>::compile(CodeGenerator& generator) const {
    this->index->compile(generator);
    generator.loadElement(getValueType<T>(), this->variableIndex);
}

template <class T>
void VariableArrayElement<T>::compileAssignment(CodeGenerator& generator) const {
    // the new value waits until the index is calculated
    generator.push();
    this->index->compile(generator);
    generator.pop();
    generator.storeElement(getValueType<T>(), this->variableIndex);
}
