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
    IstreamType = 13,
    OstreamType = 14,

    // statements
    If = 15,
    Else = 16,
    Switch = 17,
    Case = 18,
    Default = 19,
    For = 20,
    While = 21,
    Break = 22,
    Continue = 23,
    Return = 24,

    // console streams
    Cin = 25,
    Cout = 26,

    // operators
    Plus = 27,
    Minus = 28,
    Star = 29,
    Slash = 30,
    Assign = 31,
    PlusAssign = 32,
    MinusAssign = 33,
    StarAssign = 34,
    SlashAssign = 35,
    Equal = 36,
    NotEqual = 37,
    Less = 38,
    LessEqual = 39,
    Greater = 40,
    GreaterEqual = 41,
    Not = 42,
    Input = 43,
    Output = 44,

    // punctuation
    LeftParen = 45,
    RightParen = 46,
    LeftBrace = 47,
    RightBrace = 48,
    Comma = 49,
    Colon = 50,
    Semicolon = 51,

    // end of the source code
    EndOfFile = 52
};
