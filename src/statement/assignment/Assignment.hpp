#pragma once

#include <stdexcept>

#include "src/statement/StatementBase.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/variable/VariableBase.hpp"
#include "src/semantic/semantic_variable/SemanticVariable.hpp"


template <class T>
class Assignment: public StatementBase {
private:
    // variable = expression
    // both are not owned by the assignment
    VariableBase<T>* variable = nullptr;
    ExpressionBase<T>* expression = nullptr;
    // true for var int_t a = 5 and false for a = 5
    bool isDeclaration = false;

public:
    Assignment(VariableBase<T>* variable,
        ExpressionBase<T>* expression,
        const bool isDeclaration = false);

    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
Assignment<T>::Assignment(VariableBase<T>* variable,
    ExpressionBase<T>* expression,
    const bool isDeclaration):
        StatementBase() {
    if (!variable || !expression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->variable = variable;
    this->expression = expression;
    this->isDeclaration = isDeclaration;
}

template <class T>
StatementResult Assignment<T>::execute(SemanticCallStack& stack) {
    const T value = this->expression->evaluate(stack);
    if (this->isDeclaration) {
        // the new variable is placed on the top of the stack
        stack.pushVariable(SemanticVariable<T>(value));
    } else {
        this->variable->setVariableValue(stack, value);
    }
    return StatementResult::Normal;
}

template <class T>
StatementBase* Assignment<T>::clone() const {
    return new Assignment<T>(*this);
}

template <class T>
StatementType Assignment<T>::getStatementType() const {
    return StatementType::Assignment;
}
