#pragma once

#include <iostream>
#include <stdexcept>

#include "src/expression/ExpressionBase.hpp"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"
#include "src/statement/function_declaration/FunctionDeclaration.hpp"


template <class T>
class FunctionCall: public ExpressionBase<T> {
private:
    // the function is not owned by the call
    FunctionDeclaration<T>* function = nullptr;
    // every argument is an assignment which declares a parameter
    // mutable because executing a statement is not const
    mutable HeterogeneousVector<StatementBase> arguments;

public:
    FunctionCall(FunctionDeclaration<T>* function,
        const HeterogeneousVector<StatementBase>& arguments);

    void printMethod() const override;
    ExpressionType getExpessionType() const override;
    ExpressionBase<T>* clone() const override;
    T evaluate(SemanticCallStack& stack) const override;
};

template <class T>
FunctionCall<T>::FunctionCall(FunctionDeclaration<T>* function,
    const HeterogeneousVector<StatementBase>& arguments):
        ExpressionBase<T>() {
    if (!function) {
        throw std::runtime_error("Nullptr detected");
    }
    if (function->getParametersCount() != arguments.getSize()) {
        throw std::runtime_error("Wrong count of arguments");
    }
    this->function = function;
    this->arguments = arguments;
}

template <class T>
void FunctionCall<T>::printMethod() const {
    std::cout << "[FUNCTION_CALL][ARGUMENTS=" << this->arguments.getSize() << "]" << std::endl;
}

template <class T>
ExpressionType FunctionCall<T>::getExpessionType() const {
    return ExpressionType::FunctionCall;
}

template <class T>
ExpressionBase<T>* FunctionCall<T>::clone() const {
    return new FunctionCall<T>(*this);
}

template <class T>
T FunctionCall<T>::evaluate(SemanticCallStack& stack) const {
    // the arguments are calculated with the variables of
    // the caller and then the function takes them
    for (size_t i = 0; i < this->arguments.getSize(); i++) {
        this->arguments[i].execute(stack);
    }
    return this->function->call(stack);
}
