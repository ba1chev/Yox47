#pragma once

#include <vector>
#include <iostream>

#include "src/lang/lexer/token/Token.h"


class Lexer {
private:
    std::istream& is;
    // the position of the next symbol
    size_t row = 1;
    size_t column = 1;

    // every symbol must be taken with advance
    // so the position stays correct
    char advance();
    // skipping the comments as well
    void skipWhiteSpaces();
    
    Token readNextToken();
    Token readWord();
    Token readNumber();
    Token readCharacter();
    Token readString();
    // the symbol after the backslash
    char readEscapeSequence(const size_t startRow, const size_t startColumn);
    Token readSymbol();

public:
    Lexer(std::istream& is);

    std::vector<Token> tokenize();
};