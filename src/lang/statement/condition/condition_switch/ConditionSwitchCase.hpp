#pragma once

#include "src/lang/statement/StatementBase.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


template <class T>
class ConditionSwitchCase {
private:
    T value = T{};
    HeterogeneousVector<StatementBase> body;

public:
    ConditionSwitchCase(const T& value,
        const HeterogeneousVector<StatementBase>& body);

    const T& getValue() const;
    HeterogeneousVector<StatementBase>& getBody();
    ConditionSwitchCase* clone() const;
};

template <class T>
ConditionSwitchCase<T>::ConditionSwitchCase(const T& value,
    const HeterogeneousVector<StatementBase>& body) {
    this->value = value;
    this->body = body;
}

template <class T>
const T& ConditionSwitchCase<T>::getValue() const {
    return this->value;
}

template <class T>
HeterogeneousVector<StatementBase>& ConditionSwitchCase<T>::getBody() {
    return this->body;
}

template <class T>
ConditionSwitchCase<T>* ConditionSwitchCase<T>::clone() const {
    return new ConditionSwitchCase<T>(*this);
}
