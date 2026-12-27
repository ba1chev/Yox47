#include "src/program/Program.h"


void Program::addExpression(ExpressionBase<int>* expression) {
    this->intExpressions.pushBack(expression);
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
