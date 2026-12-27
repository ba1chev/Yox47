#pragma once

#include <stdexcept>

#include "src/statement/StatementBase.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/variable/VariableBase.hpp"
#include "src/semantic/semantic_variable/CastNumber.hpp"


// T is the type of the variable
// E is the type of the expression
template <class T, class E = T>
class Return: public StatementBase {
private:
    // the returned value is stored here 
    // because the statement itself may be a clone
    VariableBase<T>* returnVariable = nullptr;
    ExpressionBase<E>* expression = nullptr;

public:
    Return(VariableBase<T>* returnVariable,
        ExpressionBase<E>* expression);

    StatementResult execute(SemanticCallStack& stack) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T, class E>
Return<T, E>::Return(VariableBase<T>* returnVariable,
    ExpressionBase<E>* expression):
        StatementBase() {
    if (!returnVariable || !expression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->returnVariable = returnVariable;
    this->expression = expression;
}

template <class T, class E>
StatementResult Return<T, E>::execute(SemanticCallStack& stack) {
    // casting the result to the type of the function
    this->returnVariable->setVariableValue(stack,
        castNumber<T>(this->expression->evaluate(stack)));
    return StatementResult::Return;
}

template <class T, class E>
StatementBase* Return<T, E>::clone() const {
    return new Return<T, E>(*this);
}

template <class T, class E>
StatementType Return<T, E>::getStatementType() const {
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
