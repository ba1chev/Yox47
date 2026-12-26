#pragma once

#include <stdexcept>

#include "src/expression/ExpressionBase.hpp"
#include "src/statement/condition/ConditionBase.h"
#include "src/statement/condition/condition_switch/ConditionSwitchCase.hpp"


template <class T>
class ConditionSwitch: public ConditionBase {
private:
    ExpressionBase<T>* expressionToCompare = nullptr;
    HeterogeneousVector<ConditionSwitchCase<T>> cases;

public:
    ConditionSwitch(ExpressionBase<T>* expressionToCompare,
        const HeterogeneousVector<ConditionSwitchCase<T>>& cases,
        const HeterogeneousVector<StatementBase>& defaultBody);

    void execute() override;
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
void ConditionSwitch<T>::execute() {
    const T value = this->expressionToCompare->evaluate();
    for (size_t i = 0; i < this->cases.getSize(); i++) {
        if (this->cases[i].getValue() == value) {
            this->executeStatements(this->cases[i].getBody());
            return;
        }
    }
    // no case matched so the default body is executed
    this->executeStatements(this->body);
}

template <class T>
StatementBase* ConditionSwitch<T>::clone() const {
    return new ConditionSwitch<T>(*this);
}

template <class T>
ConditionType ConditionSwitch<T>::getConditionType() const {
    return ConditionType::Switch;
}
