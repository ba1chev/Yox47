#pragma once


enum class ExpressionType {
    Varibale = 0,
    Constant = 1,
    BinaryExpression = 2,
    UnaryExpression = 3,
    FunctionCall = 4,
    Stream = 5,
    StreamExpression = 6,
    StructCopy = 7,
    StructPart = 8,
    StructArrayElement = 9,
    StructValue = 10
};