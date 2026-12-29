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
    StructType = 20,

    // statements
    If = 21,
    Else = 22,
    Switch = 23,
    Case = 24,
    Default = 25,
    For = 26,
    While = 27,
    Break = 28,
    Continue = 29,
    Return = 30,

    // streams
    Open = 31,

    // operators
    Sizeof = 32,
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
    Dot = 63,
    Comma = 64,
    Colon = 65,
    Semicolon = 66,

    // end of the source code
    EndOfFile = 67,

    // other files
    Import = 68
};
