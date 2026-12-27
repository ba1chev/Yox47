#pragma once


enum class TokenType {
    // literals and names
    Identifier = 0,
    IntLiteral = 1,
    FloatLiteral = 2,
    CharLiteral = 3,
    BoolLiteral = 4,

    // declarations
    Var = 5,
    Const = 6,
    Function = 7,

    // types
    IntType = 8,
    FloatType = 9,
    CharType = 10,
    BoolType = 11,
    VoidType = 12,

    // statements
    If = 13,
    Else = 14,
    Switch = 15,
    Case = 16,
    Default = 17,
    For = 18,
    While = 19,
    Break = 20,
    Continue = 21,
    Return = 22,

    // operators
    Plus = 23,
    Minus = 24,
    Star = 25,
    Slash = 26,
    Assign = 27,
    Equal = 28,
    NotEqual = 29,
    Less = 30,
    LessEqual = 31,
    Greater = 32,
    GreaterEqual = 33,
    Not = 34,

    // punctuation
    LeftParen = 35,
    RightParen = 36,
    LeftBrace = 37,
    RightBrace = 38,
    Comma = 39,
    Colon = 40,
    Semicolon = 41,

    // end of the source code
    EndOfFile = 42
};
