#include <stdexcept>

#include "src/lang/lexer/token/Token.h"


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

std::ostream& operator << (std::ostream& os, const Token& token) {
    switch (token.tokenType) {
        case TokenType::Identifier: {
            os << "IDENTIFIER";
            break;
        }
        case TokenType::IntLiteral: {
            os << "INT_LITERAL";
            break;
        }
        case TokenType::FloatLiteral: {
            os << "FLOAT_LITERAL";
            break;
        }
        case TokenType::CharLiteral: {
            os << "CHAR_LITERAL";
            break;
        }
        case TokenType::BoolLiteral: {
            os << "BOOL_LITERAL";
            break;
        }
        case TokenType::StringLiteral: {
            os << "STRING_LITERAL";
            break;
        }
        case TokenType::Var: {
            os << "VAR";
            break;
        }
        case TokenType::Const: {
            os << "CONST";
            break;
        }
        case TokenType::Function: {
            os << "FUNCTION";
            break;
        }
        case TokenType::IntType: {
            os << "INT_TYPE";
            break;
        }
        case TokenType::SizeType: {
            os << "SIZE_TYPE";
            break;
        }
        case TokenType::FloatType: {
            os << "FLOAT_TYPE";
            break;
        }
        case TokenType::CharType: {
            os << "CHAR_TYPE";
            break;
        }
        case TokenType::BoolType: {
            os << "BOOL_TYPE";
            break;
        }
        case TokenType::VoidType: {
            os << "VOID_TYPE";
            break;
        }
        case TokenType::IstreamType: {
            os << "ISTREAM_TYPE";
            break;
        }
        case TokenType::OstreamType: {
            os << "OSTREAM_TYPE";
            break;
        }
        case TokenType::IfstreamType: {
            os << "IFSTREAM_TYPE";
            break;
        }
        case TokenType::OfstreamType: {
            os << "OFSTREAM_TYPE";
            break;
        }
        case TokenType::ArrayType: {
            os << "ARRAY_TYPE";
            break;
        }
        case TokenType::If: {
            os << "IF";
            break;
        }
        case TokenType::Else: {
            os << "ELSE";
            break;
        }
        case TokenType::Switch: {
            os << "SWITCH";
            break;
        }
        case TokenType::Case: {
            os << "CASE";
            break;
        }
        case TokenType::Default: {
            os << "DEFAULT";
            break;
        }
        case TokenType::For: {
            os << "FOR";
            break;
        }
        case TokenType::While: {
            os << "WHILE";
            break;
        }
        case TokenType::Break: {
            os << "BREAK";
            break;
        }
        case TokenType::Continue: {
            os << "CONTINUE";
            break;
        }
        case TokenType::Return: {
            os << "RETURN";
            break;
        }
        case TokenType::Cin: {
            os << "CIN";
            break;
        }
        case TokenType::Cout: {
            os << "COUT";
            break;
        }
        case TokenType::Open: {
            os << "OPEN";
            break;
        }
        case TokenType::Plus: {
            os << "PLUS";
            break;
        }
        case TokenType::Minus: {
            os << "MINUS";
            break;
        }
        case TokenType::Star: {
            os << "STAR";
            break;
        }
        case TokenType::Slash: {
            os << "SLASH";
            break;
        }
        case TokenType::Percent: {
            os << "PERCENT";
            break;
        }
        case TokenType::Assign: {
            os << "ASSIGN";
            break;
        }
        case TokenType::PlusAssign: {
            os << "PLUS_ASSIGN";
            break;
        }
        case TokenType::MinusAssign: {
            os << "MINUS_ASSIGN";
            break;
        }
        case TokenType::StarAssign: {
            os << "STAR_ASSIGN";
            break;
        }
        case TokenType::SlashAssign: {
            os << "SLASH_ASSIGN";
            break;
        }
        case TokenType::PercentAssign: {
            os << "PERCENT_ASSIGN";
            break;
        }
        case TokenType::Increment: {
            os << "INCREMENT";
            break;
        }
        case TokenType::Decrement: {
            os << "DECREMENT";
            break;
        }
        case TokenType::Equal: {
            os << "EQUAL";
            break;
        }
        case TokenType::NotEqual: {
            os << "NOT_EQUAL";
            break;
        }
        case TokenType::Less: {
            os << "LESS";
            break;
        }
        case TokenType::LessEqual: {
            os << "LESS_EQUAL";
            break;
        }
        case TokenType::Greater: {
            os << "GREATER";
            break;
        }
        case TokenType::GreaterEqual: {
            os << "GREATER_EQUAL";
            break;
        }
        case TokenType::Not: {
            os << "NOT";
            break;
        }
        case TokenType::And: {
            os << "AND";
            break;
        }
        case TokenType::Or: {
            os << "OR";
            break;
        }
        case TokenType::Input: {
            os << "INPUT";
            break;
        }
        case TokenType::Output: {
            os << "OUTPUT";
            break;
        }
        case TokenType::LeftParen: {
            os << "LEFT_PAREN";
            break;
        }
        case TokenType::RightParen: {
            os << "RIGHT_PAREN";
            break;
        }
        case TokenType::LeftBrace: {
            os << "LEFT_BRACE";
            break;
        }
        case TokenType::RightBrace: {
            os << "RIGHT_BRACE";
            break;
        }
        case TokenType::LeftBracket: {
            os << "LEFT_BRACKET";
            break;
        }
        case TokenType::RightBracket: {
            os << "RIGHT_BRACKET";
            break;
        }
        case TokenType::Comma: {
            os << "COMMA";
            break;
        }
        case TokenType::Colon: {
            os << "COLON";
            break;
        }
        case TokenType::Semicolon: {
            os << "SEMICOLON";
            break;
        }
        case TokenType::EndOfFile: {
            os << "END_OF_FILE";
            break;
        }
        default: {
            throw std::runtime_error("Not supported token type");
        }
    }

    // the end of the file has no value
    if (!token.tokenValue.empty()) {
        os << "(" << token.tokenValue << ")";
    }

    return os;
}
