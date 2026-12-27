#pragma once


enum class StatementType {
    Condition = 0,
    Loop = 1,
    Break = 2,
    Continue = 3,
    Return = 4,
    Block = 5,
    Assignment = 6,
    FunctionDeclaration = 7,
    FunctionCall = 8,
    Expression = 9,
    StreamOpen = 10,
    ArrayDeclaration = 11,
    StructDeclaration = 12,
    StructArrayDeclaration = 13,
    StructInitialization = 14,
    ArrayViewDeclaration = 15
};