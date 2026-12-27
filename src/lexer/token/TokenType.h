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
    SizeType = 10,
    FloatType = 11,
    CharType = 12,
    BoolType = 13,
    VoidType = 14,
    IstreamType = 15,
    OstreamType = 16,
    IfstreamType = 17,
    OfstreamType = 18,

    // statements
    If = 19,
    Else = 20,
    Switch = 21,
    Case = 22,
    Default = 23,
    For = 24,
    While = 25,
    Break = 26,
    Continue = 27,
    Return = 28,

    // streams
    Cin = 29,
    Cout = 30,
    Open = 31,

    // operators
    Plus = 32,
    Minus = 33,
    Star = 34,
    Slash = 35,
    Assign = 36,
    PlusAssign = 37,
    MinusAssign = 38,
    StarAssign = 39,
    SlashAssign = 40,
    Equal = 41,
    NotEqual = 42,
    Less = 43,
    LessEqual = 44,
    Greater = 45,
    GreaterEqual = 46,
    Not = 47,
    Input = 48,
    Output = 49,

    // punctuation
    LeftParen = 50,
    RightParen = 51,
    LeftBrace = 52,
    RightBrace = 53,
    Comma = 54,
    Colon = 55,
    Semicolon = 56,

    // end of the source code
    EndOfFile = 57
};
