#pragma once

#include <string>
#include <vector>
#include <stdexcept>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/statement/condition/ConditionBase.h"
#include "src/lang/statement/condition/condition_switch/ConditionSwitchCase.hpp"


template <class T>
class ConditionSwitch: public ConditionBase {
private:
    ExpressionBase<T>* expressionToCompare = nullptr;
    HeterogeneousVector<ConditionSwitchCase<T>> cases;

public:
    ConditionSwitch(ExpressionBase<T>* expressionToCompare,
        const HeterogeneousVector<ConditionSwitchCase<T>>& cases,
        const HeterogeneousVector<StatementBase>& defaultBody);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    ConditionType getConditionType() const override;
};

template <class T>
ConditionSwitch<T>::ConditionSwitch(ExpressionBase<T>* expressionToCompare,
    const HeterogeneousVector<ConditionSwitchCase<T>>& cases,
    const HeterogeneousVector<StatementBase>& defaultBody):
        ConditionBase(defaultBody) {
    if (!expressionToCompare) {
        throw std::runtime_error("Nullptr detected");
    }
    // every case must have a different value
    for (size_t i = 0; i < cases.getSize(); i++) {
        for (size_t j = i + 1; j < cases.getSize(); j++) {
            if (cases[i].getValue() == cases[j].getValue()) {
                throw std::runtime_error("Duplicate case value");
            }
        }
    }
    this->expressionToCompare = expressionToCompare;
    this->cases = cases;
}

template <class T>
StatementResult ConditionSwitch<T>::execute(SemanticCallStack& stack) {
    const T value = this->expressionToCompare->evaluate(stack);
    // the default body is executed when no case matches
    HeterogeneousVector<StatementBase>* selectedBody = &this->ifBody;
    for (size_t i = 0; i < this->cases.getSize(); i++) {
        if (this->cases[i].getValue() == value) {
            selectedBody = &this->cases[i].getBody();
            break;
        }
    }

    const StatementResult result = this->executeStatements(*selectedBody, stack);
    // a break ends only the switch, the other results are for the outer statements
    if (result == StatementResult::Break) {
        return StatementResult::Normal;
    }
    return result;
}

template <class T>
StatementBase* ConditionSwitch<T>::clone() const {
    return new ConditionSwitch<T>(*this);
}

template <class T>
ConditionType ConditionSwitch<T>::getConditionType() const {
    return ConditionType::Switch;
}

template <class T>
void ConditionSwitch<T>::compile(CodeGenerator& generator) {
    const std::string endLabel = generator.createLabel();
    std::vector<std::string> caseLabels;
    this->expressionToCompare->compile(generator);
    for (size_t i = 0; i < this->cases.getSize(); i++) {
        caseLabels.push_back(generator.createLabel());
        generator.jumpIfEqual(getValueType<T>(),
            getNumberBits<T>(this->cases[i].getValue()), caseLabels[i]);
    }

    generator.enterSwitch(endLabel);
    // the default body is executed when no case matches
    this->compileStatements(this->ifBody, generator);
    generator.jump(endLabel);
    for (size_t i = 0; i < this->cases.getSize(); i++) {
        generator.placeLabel(caseLabels[i]);
        this->compileStatements(this->cases[i].getBody(), generator);
        generator.jump(endLabel);
    }
    generator.leaveSwitch();
    generator.placeLabel(endLabel);
}
