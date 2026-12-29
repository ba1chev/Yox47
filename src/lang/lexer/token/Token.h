#pragma once

#include <string>
#include <iostream>

#include "src/lang/lexer/token/TokenType.h"
#include "src/lang/utils/source_position/SourcePosition.h"


class Token {
private:
    TokenType tokenType;
    std::string tokenValue = "";
    // where the token starts in the source code
    SourcePosition position;

public:
    Token(const TokenType tokenType, const std::string& tokenValue,
        const SourcePosition& position);

    TokenType getTokenType() const;
    const std::string& getTokenValue() const;
    const SourcePosition& getPosition() const;

    friend std::ostream& operator << (std::ostream& os, const Token& token);
};
