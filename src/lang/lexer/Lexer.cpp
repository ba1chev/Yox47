#include <cctype>
#include <string>
#include <stdexcept>
#include <unordered_map>

#include "src/lang/lexer/Lexer.h"
#include "src/lang/lexer/LexerKeywords.h"


static bool isWordStart(const int symbol) {
    return std::isalpha(symbol) || symbol == '_';
}

static bool isWordPart(const int symbol) {
    return std::isalnum(symbol) || symbol == '_';
}

static std::runtime_error createError(const std::string& message,
    const SourcePosition& position) {
    return std::runtime_error(message + position.getText());
}


Lexer::Lexer(std::istream& is, const std::string& fileName): is(is), fileName(fileName) {
    if (!is) {
        throw std::runtime_error("Cannot read the source code");
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    do {
        tokens.push_back(this->readNextToken());
    } while (tokens.back().getTokenType() != TokenType::EndOfFile);
    return tokens;
}

SourcePosition Lexer::getPosition() const {
    return SourcePosition(this->fileName, this->row, this->column);
}

char Lexer::advance() {
    const char symbol = this->is.get();
    if (symbol == '\n') {
        this->row += 1;
        this->column = 1;
    } else {
        this->column += 1;
    }
    return symbol;
}

void Lexer::skipWhiteSpaces() {
    while (true) {
        if (std::isspace(this->is.peek())) {
            this->advance();
            continue;
        }
        if (this->is.peek() != '/') {
            return;
        }

        // looking one symbol further to tell a comment from a division
        this->is.get();
        const bool isComment = this->is.peek() == '/';
        this->is.unget();
        if (!isComment) {
            return;
        }
        while (this->is.peek() != '\n' && this->is.peek() != EOF) {
            this->advance();
        }
    }
}

Token Lexer::readNextToken() {
    this->skipWhiteSpaces();

    const int symbol = this->is.peek();
    if (symbol == EOF) {
        return Token(TokenType::EndOfFile, "", this->getPosition());
    }
    if (isWordStart(symbol)) {
        return this->readWord();
    }
    if (std::isdigit(symbol)) {
        return this->readNumber();
    }
    if (symbol == '\'') {
        return this->readCharacter();
    }
    if (symbol == '"') {
        return this->readString();
    }
    return this->readSymbol();
}

Token Lexer::readWord() {
    const SourcePosition start = this->getPosition();

    std::string word;
    while (isWordPart(this->is.peek())) {
        word += this->advance();
    }

    const auto keyword = KEYWORDS.find(word);
    if (keyword != KEYWORDS.end()) {
        return Token(keyword->second, word, start);
    }
    return Token(TokenType::Identifier, word, start);
}

Token Lexer::readNumber() {
    const SourcePosition start = this->getPosition();

    std::string number;
    TokenType tokenType = TokenType::IntLiteral;
    while (std::isdigit(this->is.peek())) {
        number += this->advance();
    }

    // a point means that the number is a float
    if (this->is.peek() == '.') {
        tokenType = TokenType::FloatLiteral;
        number += this->advance();
        if (!std::isdigit(this->is.peek())) {
            throw createError("Expected a digit after '" + number + "'", start);
        }
        while (std::isdigit(this->is.peek())) {
            number += this->advance();
        }
    }

    // catching mistakes like 5abc or 1.2.3
    if (isWordPart(this->is.peek()) || this->is.peek() == '.') {
        throw createError("Invalid number '" + number + this->advance() + "'", start);
    }
    return Token(tokenType, number, start);
}

Token Lexer::readCharacter() {
    const SourcePosition start = this->getPosition();

    // skipping the opening quote
    this->advance();
    if (this->is.peek() == '\'') {
        throw createError("Empty character", start);
    }
    if (this->is.peek() == '\n' || this->is.peek() == EOF) {
        throw createError("Unclosed character", start);
    }

    char character = this->advance();
    // replacing the escape sequence with its symbol
    if (character == '\\') {
        character = this->readEscapeSequence(start);
    }

    // only one symbol is allowed between the quotes
    if (this->is.peek() != '\'') {
        throw createError("Unclosed character", start);
    }
    this->advance();
    return Token(TokenType::CharLiteral, std::string(1, character), start);
}

Token Lexer::readString() {
    const SourcePosition start = this->getPosition();

    // skipping the opening quote
    this->advance();
    std::string text = "";
    while (this->is.peek() != '"') {
        if (this->is.peek() == '\n' || this->is.peek() == EOF) {
            throw createError("Unclosed text", start);
        }
        char character = this->advance();
        if (character == '\\') {
            character = this->readEscapeSequence(start);
        }
        text += character;
    }
    this->advance();
    return Token(TokenType::StringLiteral, text, start);
}

char Lexer::readEscapeSequence(const SourcePosition& start) {
    char character = '\0';
    switch (this->is.peek()) {
        case 'n': {
            character = '\n';
            break;
        }
        case 't': {
            character = '\t';
            break;
        }
        case 'r': {
            character = '\r';
            break;
        }
        case '0': {
            character = '\0';
            break;
        }
        case '\'': {
            character = '\'';
            break;
        }
        case '"': {
            character = '"';
            break;
        }
        case '\\': {
            character = '\\';
            break;
        }
        default: {
            throw createError("Unknown escape sequence", start);
        }
    }
    this->advance();
    return character;
}

Token Lexer::readSymbol() {
    const SourcePosition start = this->getPosition();

    const char symbol = this->advance();
    const std::string value(1, symbol);

    // some symbols have a second form with one more symbol
    switch (symbol) {
        case '=': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::Equal, "==", start);
            }
            return Token(TokenType::Assign, value, start);
        }
        case '!': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::NotEqual, "!=", start);
            }
            return Token(TokenType::Not, value, start);
        }
        case '<': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::LessEqual, "<=", start);
            }
            if (this->is.peek() == '<') {
                this->advance();
                return Token(TokenType::Output, "<<", start);
            }
            return Token(TokenType::Less, value, start);
        }
        case '>': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::GreaterEqual, ">=", start);
            }
            if (this->is.peek() == '>') {
                this->advance();
                return Token(TokenType::Input, ">>", start);
            }
            return Token(TokenType::Greater, value, start);
        }
        case '+': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::PlusAssign, "+=", start);
            }
            if (this->is.peek() == '+') {
                this->advance();
                return Token(TokenType::Increment, "++", start);
            }
            return Token(TokenType::Plus, value, start);
        }
        case '-': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::MinusAssign, "-=", start);
            }
            if (this->is.peek() == '-') {
                this->advance();
                return Token(TokenType::Decrement, "--", start);
            }
            return Token(TokenType::Minus, value, start);
        }
        case '*': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::StarAssign, "*=", start);
            }
            return Token(TokenType::Star, value, start);
        }
        case '/': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::SlashAssign, "/=", start);
            }
            return Token(TokenType::Slash, value, start);
        }
        case '%': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::PercentAssign, "%=", start);
            }
            return Token(TokenType::Percent, value, start);
        }
        case '&': {
            // a single & has no meaning in the language
            if (this->is.peek() == '&') {
                this->advance();
                return Token(TokenType::And, "&&", start);
            }
            throw createError("Unexpected symbol '" + value + "'", start);
        }
        case '|': {
            // a single | has no meaning in the language
            if (this->is.peek() == '|') {
                this->advance();
                return Token(TokenType::Or, "||", start);
            }
            throw createError("Unexpected symbol '" + value + "'", start);
        }
        case '(': {
            return Token(TokenType::LeftParen, value, start);
        }
        case ')': {
            return Token(TokenType::RightParen, value, start);
        }
        case '{': {
            return Token(TokenType::LeftBrace, value, start);
        }
        case '}': {
            return Token(TokenType::RightBrace, value, start);
        }
        case '[': {
            return Token(TokenType::LeftBracket, value, start);
        }
        case ']': {
            return Token(TokenType::RightBracket, value, start);
        }
        case '.': {
            return Token(TokenType::Dot, value, start);
        }
        case ',': {
            return Token(TokenType::Comma, value, start);
        }
        case ':': {
            return Token(TokenType::Colon, value, start);
        }
        case ';': {
            return Token(TokenType::Semicolon, value, start);
        }
        default: {
            throw createError("Unexpected symbol '" + value + "'", start);
        }
    }
}
