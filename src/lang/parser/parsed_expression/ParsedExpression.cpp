#include "src/lang/parser/parsed_expression/ParsedExpression.h"


ParsedExpression::ParsedExpression(ExpressionBase<int>* expression) {
    this->type = ParsedExpressionType::Int;
    this->intExpression = expression;
}

ParsedExpression::ParsedExpression(ExpressionBase<size_t>* expression) {
    this->type = ParsedExpressionType::Size;
    this->sizeExpression = expression;
}

ParsedExpression::ParsedExpression(ExpressionBase<float>* expression) {
    this->type = ParsedExpressionType::Float;
    this->floatExpression = expression;
}

ParsedExpression::ParsedExpression(ExpressionBase<char>* expression) {
    this->type = ParsedExpressionType::Char;
    this->charExpression = expression;
}

ParsedExpression::ParsedExpression(ExpressionBase<bool>* expression) {
    this->type = ParsedExpressionType::Bool;
    this->boolExpression = expression;
}

ParsedExpression::ParsedExpression(ExpressionBase<const StreamBase*>* expression,
    const ParsedExpressionType type) {
    this->type = type;
    this->streamExpression = expression;
}

ParsedExpression::ParsedExpression(ExpressionBase<SemanticArrayBase*>* expression,
    const ParsedExpressionType type, const bool isConstant, const ParsedStruct* structure) {
    this->type = type;
    this->arrayExpression = expression;
    this->structure = structure;
    this->isConstant = isConstant;
}

ParsedExpression::ParsedExpression(ExpressionBase<StructAddress>* expression,
    const ParsedStruct* structure, const bool isConstant) {
    this->type = ParsedExpressionType::Struct;
    this->structExpression = expression;
    this->structure = structure;
    this->isConstant = isConstant;
}

ParsedExpressionType ParsedExpression::getType() const {
    return this->type;
}

ExpressionBase<int>* ParsedExpression::getIntExpression() const {
    return this->intExpression;
}

ExpressionBase<size_t>* ParsedExpression::getSizeExpression() const {
    return this->sizeExpression;
}

ExpressionBase<float>* ParsedExpression::getFloatExpression() const {
    return this->floatExpression;
}

ExpressionBase<char>* ParsedExpression::getCharExpression() const {
    return this->charExpression;
}

ExpressionBase<bool>* ParsedExpression::getBoolExpression() const {
    return this->boolExpression;
}

ExpressionBase<const StreamBase*>* ParsedExpression::getStreamExpression() const {
    return this->streamExpression;
}

ExpressionBase<SemanticArrayBase*>* ParsedExpression::getArrayExpression() const {
    return this->arrayExpression;
}

ExpressionBase<StructAddress>* ParsedExpression::getStructExpression() const {
    return this->structExpression;
}

const ParsedStruct* ParsedExpression::getStructure() const {
    return this->structure;
}

bool ParsedExpression::getIsConstant() const {
    return this->isConstant;
}
