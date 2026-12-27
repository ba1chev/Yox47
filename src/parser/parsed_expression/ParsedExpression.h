#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/parser/parsed_expression/ParsedExpressionType.h"


// the parser does not know the type of an expression
// in advance, so only one of the pointers is set
class ParsedExpression {
private:
    ParsedExpressionType type;
    ExpressionBase<int>* intExpression = nullptr;
    ExpressionBase<float>* floatExpression = nullptr;
    ExpressionBase<char>* charExpression = nullptr;
    ExpressionBase<bool>* boolExpression = nullptr;

public:
    ParsedExpression(ExpressionBase<int>* expression);
    ParsedExpression(ExpressionBase<float>* expression);
    ParsedExpression(ExpressionBase<char>* expression);
    ParsedExpression(ExpressionBase<bool>* expression);

    ParsedExpressionType getType() const;
    ExpressionBase<int>* getIntExpression() const;
    ExpressionBase<float>* getFloatExpression() const;
    ExpressionBase<char>* getCharExpression() const;
    ExpressionBase<bool>* getBoolExpression() const;
};
