#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


// owning everything created by the parser
class Program {
private:
    HeterogeneousVector<ExpressionBase<int>> intExpressions;
    HeterogeneousVector<ExpressionBase<float>> floatExpressions;
    HeterogeneousVector<ExpressionBase<char>> charExpressions;
    HeterogeneousVector<ExpressionBase<bool>> boolExpressions;

public:
    Program() = default;
    // a copy would point to the expressions of the original
    Program(const Program& other) = delete;
    Program& operator = (const Program& other) = delete;

    // the program deletes the added expressions
    void addExpression(ExpressionBase<int>* expression);
    void addExpression(ExpressionBase<float>* expression);
    void addExpression(ExpressionBase<char>* expression);
    void addExpression(ExpressionBase<bool>* expression);
};
