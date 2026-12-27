#include <stdexcept>

#include "src/lang/program/Program.h"


void Program::addExpression(ExpressionBase<int>* expression) {
    this->intExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<size_t>* expression) {
    this->sizeExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<float>* expression) {
    this->floatExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<char>* expression) {
    this->charExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<bool>* expression) {
    this->boolExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<void>* expression) {
    this->voidExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<const StreamBase*>* expression) {
    this->streamExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<SemanticArrayBase*>* expression) {
    this->arrayExpressions.pushBack(expression);
}

void Program::addExpression(ExpressionBase<StructAddress>* expression) {
    this->structExpressions.pushBack(expression);
}

void Program::addFunction(StatementBase* function) {
    this->functions.pushBack(function);
}

void Program::setMainFunction(FunctionDeclaration<int>* mainFunction) {
    this->mainFunction = mainFunction;
}

int Program::run() {
    if (!this->mainFunction) {
        throw std::runtime_error("There is no main function");
    }
    SemanticCallStack stack;
    return this->mainFunction->call(stack);
}

void Program::compile(CodeGenerator& generator) {
    if (!this->mainFunction) {
        throw std::runtime_error("There is no main function");
    }
    for (size_t i = 0; i < this->functions.getSize(); i++) {
        this->functions[i].compile(generator);
    }
    generator.finish(this->mainFunction);
}
