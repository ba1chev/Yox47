#pragma once

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/stream/StreamBase.h"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"
#include "src/lang/statement/function_declaration/FunctionDeclaration.hpp"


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
    HeterogeneousVector<ExpressionBase<StructAddress>> structExpressions;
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
    void addExpression(ExpressionBase<StructAddress>* expression);
    void addFunction(StatementBase* function);
    void setMainFunction(FunctionDeclaration<int>* mainFunction);

    // starting from main and returning its result
    int run();
    // writing assembly for all functions
    void compile(CodeGenerator& generator);
};
