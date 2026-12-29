#pragma once

#include <string>
#include <vector>
#include <iostream>

#include "src/lang/lexer/token/Token.h"
#include "src/lang/utils/source_position/SourcePosition.h"


class Lexer {
private:
    std::istream& is;
    // empty for the file which was started
    std::string fileName;
    // the position of the next symbol
    size_t row = 1;
    size_t column = 1;

    SourcePosition getPosition() const;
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
    char readEscapeSequence(const SourcePosition& start);
    Token readSymbol();

public:
    Lexer(std::istream& is, const std::string& fileName = "");

    std::vector<Token> tokenize();
};