#pragma once

#include <vector>
#include <iostream>

#include "src/lexer/token/Token.h"


class Lexer {
private:
    std::istream& is;
    size_t row = 1;
    size_t column = 1;

    char advance();
    void skipWhiteSpaces();
    
    Token readNextToken();
    Token readWord();
    Token readNumber();
    Token readCharacter();
    Token readSymbol();

public:
    Lexer(std::istream& is);

    std::vector<Token> tokenize();
};