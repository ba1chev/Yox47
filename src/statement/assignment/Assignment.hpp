#pragma once

#include <stdexcept>

#include "src/compiler/CodeGenerator.h"
#include "src/statement/StatementBase.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/variable/VariableBase.hpp"
#include "src/semantic/semantic_variable/CastNumber.hpp"
#include "src/semantic/semantic_variable/SemanticVariable.hpp"


// T is the type of the variable
// E is the type of the expression
template <class T, class E = T>
class Assignment: public StatementBase {
private:
    // variable = expression
    // both are not owned by the assignment
    VariableBase<T>* variable = nullptr;
    ExpressionBase<E>* expression = nullptr;
    // true for var int_t a = 5 and false for a = 5
    bool isDeclaration = false;

public:
    Assignment(VariableBase<T>* variable,
        ExpressionBase<E>* expression,
        const bool isDeclaration = false);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};

template <class T, class E>
Assignment<T, E>::Assignment(VariableBase<T>* variable,
    ExpressionBase<E>* expression,
    const bool isDeclaration):
        StatementBase() {
    if (!variable || !expression) {
        throw std::runtime_error("Nullptr detected");
    }
    this->variable = variable;
    this->expression = expression;
    this->isDeclaration = isDeclaration;
}

template <class T, class E>
StatementResult Assignment<T, E>::execute(SemanticCallStack& stack) {
    // casting the result to the type of the variable
    const T value = castNumber<T>(this->expression->evaluate(stack));
    if (this->isDeclaration) {
        // the new variable is placed on the top of the stack
        stack.pushVariable(SemanticVariable<T>(value));
    } else {
        this->variable->setVariableValue(stack, value);
    }
    return StatementResult::Normal;
}

template <class T, class E>
StatementBase* Assignment<T, E>::clone() const {
    return new Assignment<T, E>(*this);
}

template <class T, class E>
StatementType Assignment<T, E>::getStatementType() const {
    return StatementType::Assignment;
}

template <class T, class E>
void Assignment<T, E>::compile(CodeGenerator& generator) {
    this->expression->compile(generator);
    generator.cast(getValueType<E>(), getValueType<T>());
    if (this->isDeclaration) {
        generator.declareVariable(this->variable->getVariableIndex());
    } else {
        this->variable->compileAssignment(generator);
    }
}
