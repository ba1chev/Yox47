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
    PlusAssign = 28,
    MinusAssign = 29,
    StarAssign = 30,
    SlashAssign = 31,
    Equal = 32,
    NotEqual = 33,
    Less = 34,
    LessEqual = 35,
    Greater = 36,
    GreaterEqual = 37,
    Not = 38,

    // punctuation
    LeftParen = 39,
    RightParen = 40,
    LeftBrace = 41,
    RightBrace = 42,
    Comma = 43,
    Colon = 44,
    Semicolon = 45,

    // end of the source code
    EndOfFile = 46
};
