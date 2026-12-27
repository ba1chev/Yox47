#pragma once

#include <stdexcept>
#include <type_traits>

#include "src/statement/StatementBase.h"
#include "src/expression/variable/VariableBase.hpp"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"
#include "src/statement/function_declaration/parameter/ParameterBase.h"


template <class T>
class FunctionDeclaration: public StatementBase {
private:
    HeterogeneousVector<ParameterBase> parameters;
    HeterogeneousVector<StatementBase> functionBody;
    // the return statement stores its value here
    VariableBase<T>* returnVariable = nullptr;

public:
    FunctionDeclaration(const HeterogeneousVector<ParameterBase>& parameters,
        const HeterogeneousVector<StatementBase>& functionBody,
        VariableBase<T>* returnVariable);

    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
FunctionDeclaration<T>::FunctionDeclaration(const HeterogeneousVector<ParameterBase>& parameters,
    const HeterogeneousVector<StatementBase>& functionBody,
    VariableBase<T>* returnVariable):
        StatementBase() {
    // only a void function has no return variable
    if (!std::is_void<T>::value && !returnVariable) {
        throw std::runtime_error("Nullptr detected");
    }
    this->parameters = parameters;
    this->functionBody = functionBody;
    this->returnVariable = returnVariable;
}

template <class T>
StatementResult FunctionDeclaration<T>::execute(SemanticCallStack& stack) {
    // declaring a function does not 
    // execute its body, only calling it does
    return StatementResult::Normal;
}

template <class T>
StatementBase* FunctionDeclaration<T>::clone() const {
    return new FunctionDeclaration<T>(*this);
}

template <class T>
StatementType FunctionDeclaration<T>::getStatementType() const {
    return StatementType::FunctionDeclaration;
}
