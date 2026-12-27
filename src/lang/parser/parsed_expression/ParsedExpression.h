#pragma once

#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/stream/StreamBase.h"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"
#include "src/lang/parser/parsed_expression/ParsedExpressionType.h"


class ParsedStruct;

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
    ExpressionBase<SemanticArrayBase*>* arrayExpression = nullptr;
    // nullptr for the values {1, 2} of a structure, they are kept
    // as the first values of the fields in structure
    ExpressionBase<StructAddress>* structExpression = nullptr;
    // which structure it is, not owned
    // set for an array of structures too
    const ParsedStruct* structure = nullptr;
    // used only for arrays and structures, because
    // a function works with the same one, not with a copy
    bool isConstant = false;

public:
    ParsedExpression(ExpressionBase<int>* expression);
    ParsedExpression(ExpressionBase<size_t>* expression);
    ParsedExpression(ExpressionBase<float>* expression);
    ParsedExpression(ExpressionBase<char>* expression);
    ParsedExpression(ExpressionBase<bool>* expression);
    // all streams are kept in the same way so the type is needed
    ParsedExpression(ExpressionBase<const StreamBase*>* expression,
        const ParsedExpressionType type);
    ParsedExpression(ExpressionBase<SemanticArrayBase*>* expression,
        const ParsedExpressionType type, const bool isConstant,
        const ParsedStruct* structure = nullptr);
    ParsedExpression(ExpressionBase<StructAddress>* expression,
        const ParsedStruct* structure, const bool isConstant);

    ParsedExpressionType getType() const;
    ExpressionBase<int>* getIntExpression() const;
    ExpressionBase<size_t>* getSizeExpression() const;
    ExpressionBase<float>* getFloatExpression() const;
    ExpressionBase<char>* getCharExpression() const;
    ExpressionBase<bool>* getBoolExpression() const;
    ExpressionBase<const StreamBase*>* getStreamExpression() const;
    ExpressionBase<SemanticArrayBase*>* getArrayExpression() const;
    ExpressionBase<StructAddress>* getStructExpression() const;
    const ParsedStruct* getStructure() const;
    bool getIsConstant() const;
};
