#pragma once

#include "src/expression/ExpressionBase.hpp"
#include "src/expression/stream/StreamBase.h"
#include "src/parser/parsed_expression/ParsedExpressionType.h"


// the parser does not know the type of an expression
// in advance, so only one of the pointers is set
class ParsedExpression {
private:
    ParsedExpressionType type;
    ExpressionBase<int>* intExpression = nullptr;
    ExpressionBase<size_t>* sizeExpression = nullptr;
    ExpressionBase<float>* floatExpression = nullptr;
    ExpressionBase<char>* charExpression = nullptr;
    ExpressionBase<bool>* boolExpression = nullptr;
    ExpressionBase<const StreamBase*>* streamExpression = nullptr;

public:
    ParsedExpression(ExpressionBase<int>* expression);
    ParsedExpression(ExpressionBase<size_t>* expression);
    ParsedExpression(ExpressionBase<float>* expression);
    ParsedExpression(ExpressionBase<char>* expression);
    ParsedExpression(ExpressionBase<bool>* expression);
    // all streams are kept in the same way so the type is needed
    ParsedExpression(ExpressionBase<const StreamBase*>* expression,
        const ParsedExpressionType type);

    ParsedExpressionType getType() const;
    ExpressionBase<int>* getIntExpression() const;
    ExpressionBase<size_t>* getSizeExpression() const;
    ExpressionBase<float>* getFloatExpression() const;
    ExpressionBase<char>* getCharExpression() const;
    ExpressionBase<bool>* getBoolExpression() const;
    ExpressionBase<const StreamBase*>* getStreamExpression() const;
};
