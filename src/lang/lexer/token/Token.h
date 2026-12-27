#pragma once

#include <string>
#include <cstddef>
#include <iostream>

#include "src/lang/lexer/token/TokenType.h"


class Token {
private:
    TokenType tokenType;
    std::string tokenValue = "";
    // where the token starts in the source code
    size_t row = 0;
    size_t column = 0;

public:
    Token(const TokenType tokenType, const std::string& tokenValue,
        const size_t row, const size_t column);

    TokenType getTokenType() const;
    const std::string& getTokenValue() const;
    size_t getRow() const;
    size_t getColumn() const;

    friend std::ostream& operator << (std::ostream& os, const Token& token);
};
