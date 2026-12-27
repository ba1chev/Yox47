#pragma once

#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"


// structure.field is a variable which lives in the structure
// T is the type of the field
template <class T>
class VariableStructField: public VariableBase<T> {
private:
    // not owned by the field
    // it can also be a call which returns a structure
    // or the address of one element of an array
    ExpressionBase<StructAddress>* structure = nullptr;
    size_t offset = 0;

public:
    VariableStructField(const std::string& fieldName, const size_t offset,
        ExpressionBase<StructAddress>* structure);

    T evaluate(SemanticCallStack& stack) const override;
    void setVariableValue(SemanticCallStack& stack, const T& variableValue) override;
    void compile(CodeGenerator& generator) const override;
    void compileAssignment(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase<T>* clone() const override;
    VariableType getVariableType() const override;
};

template <class T>
VariableStructField<T>::VariableStructField(const std::string& fieldName, const size_t offset,
    ExpressionBase<StructAddress>* structure):
        // a field has no place of its own in the stack
        VariableBase<T>(fieldName, 0) {
    if (!structure) {
        throw std::runtime_error("Nullptr detected");
    }
    this->structure = structure;
    this->offset = offset;
}

template <class T>
T VariableStructField<T>::evaluate(SemanticCallStack& stack) const {
    return readField<T>(this->structure->evaluate(stack), this->offset);
}

template <class T>
void VariableStructField<T>::setVariableValue(SemanticCallStack& stack, const T& variableValue) {
    writeField<T>(this->structure->evaluate(stack), this->offset, variableValue);
}

template <class T>
void VariableStructField<T>::write(std::ostream& os) const {
    os << *this->structure << "." << this->variableName;
}

template <class T>
ExpressionBase<T>* VariableStructField<T>::clone() const {
    return new VariableStructField<T>(*this);
}

template <class T>
VariableType VariableStructField<T>::getVariableType() const {
    return VariableType::StructField;
}

template <class T>
void VariableStructField<T>::compile(CodeGenerator& generator) const {
    this->structure->compile(generator);
    generator.loadField(getValueType<T>(), this->offset);
}

template <class T>
void VariableStructField<T>::compileAssignment(CodeGenerator& generator) const {
    // the new value waits until the structure is found
    generator.push();
    this->structure->compile(generator);
    generator.pop();
    generator.storeField(getValueType<T>(), this->offset);
}
