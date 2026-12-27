#pragma once

#include <vector>
#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/semantic/semantic_array/SemanticArray.hpp"


// var arr_t int_t array[3] = {1, 2, 3}
// T is the type of the elements
template <class T>
class ArrayDeclaration: public StatementBase {
private:
    size_t size = 0;
    // not owned by the declaration
    // the elements without a value stay zero
    std::vector<ExpressionBase<T>*> values;

public:
    ArrayDeclaration(const size_t size,
        const std::vector<ExpressionBase<T>*>& values);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
ArrayDeclaration<T>::ArrayDeclaration(const size_t size,
    const std::vector<ExpressionBase<T>*>& values):
        StatementBase() {
    if (values.size() > size) {
        throw std::runtime_error("Too many values for the array");
    }
    for (size_t i = 0; i < values.size(); i++) {
        if (!values[i]) {
            throw std::runtime_error("Nullptr detected");
        }
    }
    this->size = size;
    this->values = values;
}

template <class T>
StatementResult ArrayDeclaration<T>::execute(SemanticCallStack& stack) {
    SemanticArray<T>* array = new SemanticArray<T>(this->size);
    // the stack owns the array before the values are
    // calculated, because any of them can throw an error
    stack.pushVariable(array);
    for (size_t i = 0; i < this->values.size(); i++) {
        array->setElement(i, this->values[i]->evaluate(stack));
    }
    return StatementResult::Normal;
}

template <class T>
StatementBase* ArrayDeclaration<T>::clone() const {
    return new ArrayDeclaration<T>(*this);
}

template <class T>
StatementType ArrayDeclaration<T>::getStatementType() const {
    return StatementType::ArrayDeclaration;
}

template <class T>
void ArrayDeclaration<T>::compile(CodeGenerator& generator) {
    const size_t arrayIndex = generator.createArray(getValueType<T>(), this->size);
    for (size_t i = 0; i < this->values.size(); i++) {
        this->values[i]->compile(generator);
        generator.push();
        generator.loadNumber(ValueType::Size, i);
        generator.pop();
        generator.storeElement(getValueType<T>(), arrayIndex);
    }
}
