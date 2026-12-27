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
    ArrayType = 19,

    // statements
    If = 20,
    Else = 21,
    Switch = 22,
    Case = 23,
    Default = 24,
    For = 25,
    While = 26,
    Break = 27,
    Continue = 28,
    Return = 29,

    // streams
    Cin = 30,
    Cout = 31,
    Open = 32,

    // operators
    Plus = 33,
    Minus = 34,
    Star = 35,
    Slash = 36,
    Assign = 37,
    PlusAssign = 38,
    MinusAssign = 39,
    StarAssign = 40,
    SlashAssign = 41,
    Equal = 42,
    NotEqual = 43,
    Less = 44,
    LessEqual = 45,
    Greater = 46,
    GreaterEqual = 47,
    Not = 48,
    Input = 49,
    Output = 50,

    // punctuation
    LeftParen = 51,
    RightParen = 52,
    LeftBrace = 53,
    RightBrace = 54,
    LeftBracket = 55,
    RightBracket = 56,
    Comma = 57,
    Colon = 58,
    Semicolon = 59,

    // end of the source code
    EndOfFile = 60
};
