#pragma once

#include <string>
#include <unordered_map>

#include "src/lang/lexer/token/Token.h"


// every word which is not here is an identifier
static const std::unordered_map<std::string, TokenType> KEYWORDS = {
    {"var", TokenType::Var},
    {"const", TokenType::Const},
    {"func_t", TokenType::Function},
    {"int_t", TokenType::IntType},
    {"size_t", TokenType::SizeType},
    {"float_t", TokenType::FloatType},
    {"char_t", TokenType::CharType},
    {"bool_t", TokenType::BoolType},
    {"void_t", TokenType::VoidType},
    {"istream_t", TokenType::IstreamType},
    {"ostream_t", TokenType::OstreamType},
    {"ifstream_t", TokenType::IfstreamType},
    {"ofstream_t", TokenType::OfstreamType},
    {"arr_t", TokenType::ArrayType},
    {"struct_t", TokenType::StructType},
    {"true", TokenType::BoolLiteral},
    {"false", TokenType::BoolLiteral},
    {"if", TokenType::If},
    {"else", TokenType::Else},
    {"switch", TokenType::Switch},
    {"case", TokenType::Case},
    {"default", TokenType::Default},
    {"for", TokenType::For},
    {"while", TokenType::While},
    {"break", TokenType::Break},
    {"continue", TokenType::Continue},
    {"return", TokenType::Return},
    {"cin", TokenType::Cin},
    {"cout", TokenType::Cout},
    {"open", TokenType::Open},
    {"sizeof", TokenType::Sizeof}
};