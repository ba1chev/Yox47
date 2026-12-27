#pragma once

#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/expression/ExpressionBase.hpp"


// an expression on its own line, the result is not used
template <class T>
class ExpressionStatement: public StatementBase {
private:
    // the expression is not owned by the statement
    ExpressionBase<T>* expression = nullptr;

public:
    ExpressionStatement(ExpressionBase<T>* expression);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
ExpressionStatement<T>::ExpressionStatement(ExpressionBase<T>* expression):
    StatementBase() {
    if (!expression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->expression = expression;
}

template <class T>
StatementResult ExpressionStatement<T>::execute(SemanticCallStack& stack) {
    this->expression->evaluate(stack);
    return StatementResult::Normal;
}

template <class T>
StatementBase* ExpressionStatement<T>::clone() const {
    return new ExpressionStatement<T>(*this);
}

template <class T>
StatementType ExpressionStatement<T>::getStatementType() const {
    return StatementType::Expression;
}

template <class T>
void ExpressionStatement<T>::compile(CodeGenerator& generator) {
    this->expression->compile(generator);
}
