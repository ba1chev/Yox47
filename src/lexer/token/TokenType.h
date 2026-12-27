#pragma once


enum class TokenType {
    // literals and names
    Identifier = 0,
    IntLiteral = 1,
    FloatLiteral = 2,
    CharLiteral = 3,
    BoolLiteral = 4,
    StringLiteral = 5,

    // declarations
    Var = 6,
    Const = 7,
    Function = 8,

    // types
    IntType = 9,
    FloatType = 10,
    CharType = 11,
    BoolType = 12,
    VoidType = 13,
    IstreamType = 14,
    OstreamType = 15,
    IfstreamType = 16,
    OfstreamType = 17,

    // statements
    If = 18,
    Else = 19,
    Switch = 20,
    Case = 21,
    Default = 22,
    For = 23,
    While = 24,
    Break = 25,
    Continue = 26,
    Return = 27,

    // streams
    Cin = 28,
    Cout = 29,
    Open = 30,

    // operators
    Plus = 31,
    Minus = 32,
    Star = 33,
    Slash = 34,
    Assign = 35,
    PlusAssign = 36,
    MinusAssign = 37,
    StarAssign = 38,
    SlashAssign = 39,
    Equal = 40,
    NotEqual = 41,
    Less = 42,
    LessEqual = 43,
    Greater = 44,
    GreaterEqual = 45,
    Not = 46,
    Input = 47,
    Output = 48,

    // punctuation
    LeftParen = 49,
    RightParen = 50,
    LeftBrace = 51,
    RightBrace = 52,
    Comma = 53,
    Colon = 54,
    Semicolon = 55,

    // end of the source code
    EndOfFile = 56
};
