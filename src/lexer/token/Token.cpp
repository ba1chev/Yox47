#include "src/lexer/token/Token.h"


Token::Token(const TokenType tokenType, const std::string& tokenValue,
    const size_t row, const size_t column) {
    this->tokenType = tokenType;
    this->tokenValue = tokenValue;
    this->row = row;
    this->column = column;
}

TokenType Token::getTokenType() const {
    return this->tokenType;
}

const std::string& Token::getTokenValue() const {
    return this->tokenValue;
}

size_t Token::getRow() const {
    return this->row;
}

size_t Token::getColumn() const {
    return this->column;
}
