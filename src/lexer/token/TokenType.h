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
    Increment = 44,
    Decrement = 45,
    Equal = 46,
    NotEqual = 47,
    Less = 48,
    LessEqual = 49,
    Greater = 50,
    GreaterEqual = 51,
    Not = 52,
    And = 53,
    Or = 54,
    Input = 55,
    Output = 56,

    // punctuation
    LeftParen = 57,
    RightParen = 58,
    LeftBrace = 59,
    RightBrace = 60,
    LeftBracket = 61,
    RightBracket = 62,
    Comma = 63,
    Colon = 64,
    Semicolon = 65,

    // end of the source code
    EndOfFile = 66
};
