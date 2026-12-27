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
    Cin = 31,
    Cout = 32,
    Open = 33,

    // operators
    Sizeof = 34,
    Plus = 35,
    Minus = 36,
    Star = 37,
    Slash = 38,
    Percent = 39,
    Assign = 40,
    PlusAssign = 41,
    MinusAssign = 42,
    StarAssign = 43,
    SlashAssign = 44,
    PercentAssign = 45,
    Increment = 46,
    Decrement = 47,
    Equal = 48,
    NotEqual = 49,
    Less = 50,
    LessEqual = 51,
    Greater = 52,
    GreaterEqual = 53,
    Not = 54,
    And = 55,
    Or = 56,
    Input = 57,
    Output = 58,

    // punctuation
    LeftParen = 59,
    RightParen = 60,
    LeftBrace = 61,
    RightBrace = 62,
    LeftBracket = 63,
    RightBracket = 64,
    Dot = 65,
    Comma = 66,
    Colon = 67,
    Semicolon = 68,

    // end of the source code
    EndOfFile = 69
};
