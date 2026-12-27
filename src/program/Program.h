#pragma once

#include "src/compiler/CodeGenerator.h"
#include "src/statement/StatementBase.h"
#include "src/expression/ExpressionBase.hpp"
#include "src/expression/stream/StreamBase.h"
#include "src/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/semantic/semantic_array/SemanticArrayBase.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"
#include "src/statement/function_declaration/FunctionDeclaration.hpp"


// owning everything created by the parser
class Program {
private:
    HeterogeneousVector<ExpressionBase<int>> intExpressions;
    HeterogeneousVector<ExpressionBase<size_t>> sizeExpressions;
    HeterogeneousVector<ExpressionBase<float>> floatExpressions;
    HeterogeneousVector<ExpressionBase<char>> charExpressions;
    HeterogeneousVector<ExpressionBase<bool>> boolExpressions;
    HeterogeneousVector<ExpressionBase<void>> voidExpressions;
    HeterogeneousVector<ExpressionBase<const StreamBase*>> streamExpressions;
    HeterogeneousVector<ExpressionBase<SemanticArrayBase*>> arrayExpressions;
    HeterogeneousVector<ExpressionBase<SemanticStruct*>> structExpressions;
    HeterogeneousVector<StatementBase> functions;
    // one of the functions above
    FunctionDeclaration<int>* mainFunction = nullptr;

public:
    Program() = default;
    // a copy would point to the expressions of the original
    Program(const Program& other) = delete;
    Program& operator = (const Program& other) = delete;
    Program(Program&& other) = default;
    Program& operator = (Program&& other) = default;

    // the program deletes everything added to it
    void addExpression(ExpressionBase<int>* expression);
    void addExpression(ExpressionBase<size_t>* expression);
    void addExpression(ExpressionBase<float>* expression);
    void addExpression(ExpressionBase<char>* expression);
    void addExpression(ExpressionBase<bool>* expression);
    void addExpression(ExpressionBase<void>* expression);
    void addExpression(ExpressionBase<const StreamBase*>* expression);
    void addExpression(ExpressionBase<SemanticArrayBase*>* expression);
    void addExpression(ExpressionBase<SemanticStruct*>* expression);
    void addFunction(StatementBase* function);
    void setMainFunction(FunctionDeclaration<int>* mainFunction);

    // starting from main and returning its result
    int run();
    // writing assembly for all functions
    void compile(CodeGenerator& generator);
};
