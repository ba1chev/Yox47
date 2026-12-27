#pragma once

#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/statement/condition/ConditionBase.h"


class ConditionIf: public ConditionBase {
protected:
    // the condition is not owned by the statement
    ExpressionBase<bool>* condition = nullptr;

public:
    ConditionIf(ExpressionBase<bool>* condition,
        const HeterogeneousVector<StatementBase>& body);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    ConditionType getConditionType() const override;
};
