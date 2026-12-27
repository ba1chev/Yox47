#pragma once

#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/expression/function_call/FunctionCall.hpp"


// a call on its own line, the result is not used
template <class T>
class FunctionCallStatement: public StatementBase {
private:
    // the call is not owned by the statement
    FunctionCall<T>* functionCall = nullptr;

public:
    FunctionCallStatement(FunctionCall<T>* functionCall);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
FunctionCallStatement<T>::FunctionCallStatement(FunctionCall<T>* functionCall):
    StatementBase() {
    if (!functionCall) {
        throw std::runtime_error("Nullptr detected");
    }
    this->functionCall = functionCall;
}

template <class T>
StatementResult FunctionCallStatement<T>::execute(SemanticCallStack& stack) {
    this->functionCall->evaluate(stack);
    return StatementResult::Normal;
}

template <class T>
StatementBase* FunctionCallStatement<T>::clone() const {
    return new FunctionCallStatement<T>(*this);
}

template <class T>
StatementType FunctionCallStatement<T>::getStatementType() const {
    return StatementType::FunctionCall;
}

template <class T>
void FunctionCallStatement<T>::compile(CodeGenerator& generator) {
    this->functionCall->compile(generator);
}
