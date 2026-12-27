#pragma once

#include <stdexcept>
#include <type_traits>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/statement/StatementError.h"
#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/semantic/semantic_variable/SemanticVariable.hpp"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"
#include "src/lang/statement/function_declaration/parameter/ParameterBase.h"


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

    size_t getParametersCount() const;
    // needed for recursion because the body
    // has to call a function which already exists
    void setFunctionBody(const HeterogeneousVector<StatementBase>& functionBody);
    // the arguments must already be on the top of the stack
    T call(SemanticCallStack& stack);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
FunctionDeclaration<T>::FunctionDeclaration(const HeterogeneousVector<ParameterBase>& parameters,
    const HeterogeneousVector<StatementBase>& functionBody,
    VariableBase<T>* returnVariable):
        StatementBase() {
    // only a void function has no return variable
    if constexpr (!std::is_void<T>::value) {
        if (!returnVariable) {
            throw std::runtime_error("Nullptr detected");
        }
        if (returnVariable->getVariableIndex() != parameters.getSize()) {
            throw std::runtime_error("The return variable must be right after the parameters");
        }
    }
    this->parameters = parameters;
    this->functionBody = functionBody;
    this->returnVariable = returnVariable;
}

template <class T>
size_t FunctionDeclaration<T>::getParametersCount() const {
    return this->parameters.getSize();
}

template <class T>
void FunctionDeclaration<T>::setFunctionBody(const HeterogeneousVector<StatementBase>& functionBody) {
    this->functionBody = functionBody;
}

template <class T>
T FunctionDeclaration<T>::call(SemanticCallStack& stack) {
    stack.pushFrame(this->parameters.getSize());
    if constexpr (std::is_void<T>::value) {
        this->executeStatements(this->functionBody, stack);
        stack.popFrame();
    } else {
        // making a place for the result right after the arguments
        stack.pushVariable(SemanticVariable<T>(T{}));
        if (this->executeStatements(this->functionBody, stack) != StatementResult::Return) {
            throw StatementError("The function has ended without a return",
                this->row, this->column);
        }
        // reading the result before its place is removed
        const T result = this->returnVariable->evaluate(stack);
        stack.popFrame();
        return result;
    }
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

template <class T>
void FunctionDeclaration<T>::compile(CodeGenerator& generator) {
    generator.setPosition(this->row, this->column);
    generator.enterFunction(this, this->parameters.getSize(), std::is_void<T>::value);
    this->compileStatements(this->functionBody, generator);
    generator.leaveFunction(std::is_void<T>::value);
}
