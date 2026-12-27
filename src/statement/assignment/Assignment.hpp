#pragma once

#include <stdexcept>

#include "src/statement/StatementBase.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/variable/VariableBase.hpp"


template <class T>
class Assignment: public StatementBase {
private:
    // variable = expression
    // both are not owned by the assignment
    VariableBase<T>* variable = nullptr;
    ExpressionBase<T>* expression = nullptr;

public:
    Assignment(VariableBase<T>* variable,
        ExpressionBase<T>* expression);

    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
Assignment<T>::Assignment(VariableBase<T>* variable,
    ExpressionBase<T>* expression):
        StatementBase() {
    if (!variable || !expression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->variable = variable;
    this->expression = expression;
}

template <class T>
StatementResult Assignment<T>::execute(SemanticCallStack& stack) {
    this->variable->setVariableValue(stack, this->expression->evaluate(stack));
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
