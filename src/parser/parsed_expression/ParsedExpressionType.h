#pragma once


enum class ParsedExpressionType {
    Int = 0,
    Float = 1,
    Char = 2,
    Bool = 3,
    // only for functions, an expression always has a value
    Void = 4,
    Istream = 5,
    Ostream = 6,
    Ifstream = 7,
    Ofstream = 8,
    Size = 9,
    // the arrays by the type of their elements
    IntArray = 10,
    SizeArray = 11,
    FloatArray = 12,
    CharArray = 13,
    BoolArray = 14,
    Struct = 15,
    StructArray = 16
};
