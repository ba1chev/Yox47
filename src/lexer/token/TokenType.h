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
    Percent = 37,
    Assign = 38,
    PlusAssign = 39,
    MinusAssign = 40,
    StarAssign = 41,
    SlashAssign = 42,
    PercentAssign = 43,
    Equal = 44,
    NotEqual = 45,
    Less = 46,
    LessEqual = 47,
    Greater = 48,
    GreaterEqual = 49,
    Not = 50,
    And = 51,
    Or = 52,
    Input = 53,
    Output = 54,

    // punctuation
    LeftParen = 55,
    RightParen = 56,
    LeftBrace = 57,
    RightBrace = 58,
    LeftBracket = 59,
    RightBracket = 60,
    Comma = 61,
    Colon = 62,
    Semicolon = 63,

    // end of the source code
    EndOfFile = 64
};
