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

    // statements
    If = 12,
    Else = 13,
    Switch = 14,
    Case = 15,
    Default = 16,
    For = 17,
    While = 18,
    Break = 19,
    Continue = 20,
    Return = 21,

    // operators
    Plus = 22,
    Minus = 23,
    Star = 24,
    Slash = 25,
    Assign = 26,
    Equal = 27,
    NotEqual = 28,
    Less = 29,
    LessEqual = 30,
    Greater = 31,
    GreaterEqual = 32,
    Not = 33,

    // punctuation
    LeftParen = 34,
    RightParen = 35,
    LeftBrace = 36,
    RightBrace = 37,
    Comma = 38,
    Colon = 39,
    Semicolon = 40,

    // end of the source code
    EndOfFile = 41
};
