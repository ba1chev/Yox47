#pragma once

#include <stdexcept>

#include "src/statement/StatementBase.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/variable/VariableBase.hpp"


template <class T>
class Return: public StatementBase {
private:
    // the returned value is stored here 
    // because the statement itself may be a clone
    VariableBase<T>* returnVariable = nullptr;
    ExpressionBase<T>* expression = nullptr;

public:
    Return(VariableBase<T>* returnVariable,
        ExpressionBase<T>* expression);

    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T>
Return<T>::Return(VariableBase<T>* returnVariable,
    ExpressionBase<T>* expression):
        StatementBase() {
    if (!returnVariable || !expression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->returnVariable = returnVariable;
    this->expression = expression;
}

template <class T>
StatementResult Return<T>::execute(SemanticCallStack& stack) {
    this->returnVariable->setVariableValue(stack, this->expression->evaluate(stack));
    return StatementResult::Return;
}

template <class T>
StatementBase* Return<T>::clone() const {
    return new Return<T>(*this);
}

template <class T>
StatementType Return<T>::getStatementType() const {
    return StatementType::Return;
}

// a void function returns without a value
template <>
class Return<void>: public StatementBase {
public:
    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

inline StatementResult Return<void>::execute(SemanticCallStack& stack) {
    return StatementResult::Return;
}

inline StatementBase* Return<void>::clone() const {
    return new Return<void>(*this);
}

inline StatementType Return<void>::getStatementType() const {
    return StatementType::Return;
}
