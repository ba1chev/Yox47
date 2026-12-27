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
    const size_t row, const size_t column) {
    return std::runtime_error(message + " at row " + std::to_string(row) +
        ", column " + std::to_string(column));
}


Lexer::Lexer(std::istream& is): is(is) {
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
        return Token(TokenType::EndOfFile, "", this->row, this->column);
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
    const size_t startRow = this->row;
    const size_t startColumn = this->column;

    std::string word;
    while (isWordPart(this->is.peek())) {
        word += this->advance();
    }

    const auto keyword = KEYWORDS.find(word);
    if (keyword != KEYWORDS.end()) {
        return Token(keyword->second, word, startRow, startColumn);
    }
    return Token(TokenType::Identifier, word, startRow, startColumn);
}

Token Lexer::readNumber() {
    const size_t startRow = this->row;
    const size_t startColumn = this->column;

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
            throw createError("Expected a digit after '" + number + "'",
                startRow, startColumn);
        }
        while (std::isdigit(this->is.peek())) {
            number += this->advance();
        }
    }

    // catching mistakes like 5abc or 1.2.3
    if (isWordPart(this->is.peek()) || this->is.peek() == '.') {
        throw createError("Invalid number '" + number + this->advance() + "'",
            startRow, startColumn);
    }
    return Token(tokenType, number, startRow, startColumn);
}

Token Lexer::readCharacter() {
    const size_t startRow = this->row;
    const size_t startColumn = this->column;

    // skipping the opening quote
    this->advance();
    if (this->is.peek() == '\'') {
        throw createError("Empty character", startRow, startColumn);
    }
    if (this->is.peek() == '\n' || this->is.peek() == EOF) {
        throw createError("Unclosed character", startRow, startColumn);
    }

    char character = this->advance();
    // replacing the escape sequence with its symbol
    if (character == '\\') {
        character = this->readEscapeSequence(startRow, startColumn);
    }

    // only one symbol is allowed between the quotes
    if (this->is.peek() != '\'') {
        throw createError("Unclosed character", startRow, startColumn);
    }
    this->advance();
    return Token(TokenType::CharLiteral, std::string(1, character),
        startRow, startColumn);
}

Token Lexer::readString() {
    const size_t startRow = this->row;
    const size_t startColumn = this->column;

    // skipping the opening quote
    this->advance();
    std::string text = "";
    while (this->is.peek() != '"') {
        if (this->is.peek() == '\n' || this->is.peek() == EOF) {
            throw createError("Unclosed text", startRow, startColumn);
        }
        char character = this->advance();
        if (character == '\\') {
            character = this->readEscapeSequence(startRow, startColumn);
        }
        text += character;
    }
    this->advance();
    return Token(TokenType::StringLiteral, text, startRow, startColumn);
}

char Lexer::readEscapeSequence(const size_t startRow, const size_t startColumn) {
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
            throw createError("Unknown escape sequence", startRow, startColumn);
        }
    }
    this->advance();
    return character;
}

Token Lexer::readSymbol() {
    const size_t startRow = this->row;
    const size_t startColumn = this->column;

    const char symbol = this->advance();
    const std::string value(1, symbol);

    // some symbols have a second form with one more symbol
    switch (symbol) {
        case '=': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::Equal, "==", startRow, startColumn);
            }
            return Token(TokenType::Assign, value, startRow, startColumn);
        }
        case '!': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::NotEqual, "!=", startRow, startColumn);
            }
            return Token(TokenType::Not, value, startRow, startColumn);
        }
        case '<': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::LessEqual, "<=", startRow, startColumn);
            }
            if (this->is.peek() == '<') {
                this->advance();
                return Token(TokenType::Output, "<<", startRow, startColumn);
            }
            return Token(TokenType::Less, value, startRow, startColumn);
        }
        case '>': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::GreaterEqual, ">=", startRow, startColumn);
            }
            if (this->is.peek() == '>') {
                this->advance();
                return Token(TokenType::Input, ">>", startRow, startColumn);
            }
            return Token(TokenType::Greater, value, startRow, startColumn);
        }
        case '+': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::PlusAssign, "+=", startRow, startColumn);
            }
            if (this->is.peek() == '+') {
                this->advance();
                return Token(TokenType::Increment, "++", startRow, startColumn);
            }
            return Token(TokenType::Plus, value, startRow, startColumn);
        }
        case '-': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::MinusAssign, "-=", startRow, startColumn);
            }
            if (this->is.peek() == '-') {
                this->advance();
                return Token(TokenType::Decrement, "--", startRow, startColumn);
            }
            return Token(TokenType::Minus, value, startRow, startColumn);
        }
        case '*': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::StarAssign, "*=", startRow, startColumn);
            }
            return Token(TokenType::Star, value, startRow, startColumn);
        }
        case '/': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::SlashAssign, "/=", startRow, startColumn);
            }
            return Token(TokenType::Slash, value, startRow, startColumn);
        }
        case '%': {
            if (this->is.peek() == '=') {
                this->advance();
                return Token(TokenType::PercentAssign, "%=", startRow, startColumn);
            }
            return Token(TokenType::Percent, value, startRow, startColumn);
        }
        case '&': {
            // a single & has no meaning in the language
            if (this->is.peek() == '&') {
                this->advance();
                return Token(TokenType::And, "&&", startRow, startColumn);
            }
            throw createError("Unexpected symbol '" + value + "'",
                startRow, startColumn);
        }
        case '|': {
            // a single | has no meaning in the language
            if (this->is.peek() == '|') {
                this->advance();
                return Token(TokenType::Or, "||", startRow, startColumn);
            }
            throw createError("Unexpected symbol '" + value + "'",
                startRow, startColumn);
        }
        case '(': {
            return Token(TokenType::LeftParen, value, startRow, startColumn);
        }
        case ')': {
            return Token(TokenType::RightParen, value, startRow, startColumn);
        }
        case '{': {
            return Token(TokenType::LeftBrace, value, startRow, startColumn);
        }
        case '}': {
            return Token(TokenType::RightBrace, value, startRow, startColumn);
        }
        case '[': {
            return Token(TokenType::LeftBracket, value, startRow, startColumn);
        }
        case ']': {
            return Token(TokenType::RightBracket, value, startRow, startColumn);
        }
        case '.': {
            return Token(TokenType::Dot, value, startRow, startColumn);
        }
        case ',': {
            return Token(TokenType::Comma, value, startRow, startColumn);
        }
        case ':': {
            return Token(TokenType::Colon, value, startRow, startColumn);
        }
        case ';': {
            return Token(TokenType::Semicolon, value, startRow, startColumn);
        }
        default: {
            throw createError("Unexpected symbol '" + value + "'",
                startRow, startColumn);
        }
    }
}
