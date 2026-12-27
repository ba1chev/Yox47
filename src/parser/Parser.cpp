#include <type_traits>

#include "src/parser/Parser.h"
#include "src/expression/constant/constant_char/ConstantChar.h"
#include "src/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/expression/constant/constant_num/constant_float/ConstantFloat.h"
#include "src/expression/unary_expression/unary_expression_not/UnaryExpressionNot.hpp"
#include "src/expression/binary_expression/binary_expression_less/BinaryExpressionLess.hpp"
#include "src/expression/binary_expression/binary_expression_equal/BinaryExpressionEqual.hpp"
#include "src/expression/unary_expression/unary_expression_negation/UnaryExpressionNegation.hpp"
#include "src/expression/binary_expression/binary_expression_greater/BinaryExpressionGreater.hpp"
#include "src/expression/binary_expression/binary_expression_addition/BinaryExpressionAddition.hpp"
#include "src/expression/binary_expression/binary_expression_division/BinaryExpressionDivision.hpp"
#include "src/expression/binary_expression/binary_expression_not_equal/BinaryExpressionNotEqual.hpp"
#include "src/expression/binary_expression/binary_expression_less_equal/BinaryExpressionLessEqual.hpp"
#include "src/expression/binary_expression/binary_expression_subtraction/BinaryExpressionSubtraction.hpp"
#include "src/expression/binary_expression/binary_expression_greater_equal/BinaryExpressionGreaterEqual.hpp"
#include "src/expression/binary_expression/binary_expression_multiplication/BinaryExpressionMultiplication.hpp"


Parser::Parser(const std::vector<Token>& tokens) {
    if (tokens.empty() || tokens.back().getTokenType() != TokenType::EndOfFile) {
        throw std::runtime_error("The tokens must end with an end of file");
    }
    this->tokens = tokens;
}

const Token& Parser::peek() const {
    return this->tokens[this->position];
}

const Token& Parser::advance() {
    const Token& token = this->peek();
    // never going after the end of the file
    if (token.getTokenType() != TokenType::EndOfFile) {
        this->position += 1;
    }
    return token;
}

const Token& Parser::expect(const TokenType tokenType, const std::string& expected) {
    if (this->peek().getTokenType() != tokenType) {
        throw this->createError("Expected " + expected, this->peek());
    }
    return this->advance();
}

std::runtime_error Parser::createError(const std::string& message, const Token& token) const {
    return std::runtime_error(message + " at row " + std::to_string(token.getRow()) +
        ", column " + std::to_string(token.getColumn()));
}

ParsedExpression Parser::parseExpression() {
    return this->parseEquality();
}

ParsedExpression Parser::parseEquality() {
    ParsedExpression left = this->parseComparison();
    while (this->peek().getTokenType() == TokenType::Equal ||
        this->peek().getTokenType() == TokenType::NotEqual) {
        const Token& operatorToken = this->advance();
        left = this->createBinary(operatorToken, left, this->parseComparison());
    }
    return left;
}

ParsedExpression Parser::parseComparison() {
    ParsedExpression left = this->parseAddition();
    while (this->peek().getTokenType() == TokenType::Less ||
        this->peek().getTokenType() == TokenType::LessEqual ||
        this->peek().getTokenType() == TokenType::Greater ||
        this->peek().getTokenType() == TokenType::GreaterEqual) {
        const Token& operatorToken = this->advance();
        left = this->createBinary(operatorToken, left, this->parseAddition());
    }
    return left;
}

ParsedExpression Parser::parseAddition() {
    ParsedExpression left = this->parseMultiplication();
    while (this->peek().getTokenType() == TokenType::Plus ||
        this->peek().getTokenType() == TokenType::Minus) {
        const Token& operatorToken = this->advance();
        left = this->createBinary(operatorToken, left, this->parseMultiplication());
    }
    return left;
}

ParsedExpression Parser::parseMultiplication() {
    ParsedExpression left = this->parseUnary();
    while (this->peek().getTokenType() == TokenType::Star ||
        this->peek().getTokenType() == TokenType::Slash) {
        const Token& operatorToken = this->advance();
        left = this->createBinary(operatorToken, left, this->parseUnary());
    }
    return left;
}

ParsedExpression Parser::parseUnary() {
    if (this->peek().getTokenType() == TokenType::Minus) {
        const Token& operatorToken = this->advance();
        return this->createNegation(operatorToken, this->parseUnary());
    }
    if (this->peek().getTokenType() == TokenType::Not) {
        this->advance();
        return this->createNot(this->parseUnary());
    }
    return this->parsePrimary();
}

ParsedExpression Parser::parsePrimary() {
    const Token& token = this->advance();
    const std::string& value = token.getTokenValue();

    switch (token.getTokenType()) {
        case TokenType::IntLiteral: {
            try {
                return this->addExpression<int>(new ConstantInt(std::stoi(value)));
            } catch (const std::out_of_range&) {
                throw this->createError("Too big number '" + value + "'", token);
            }
        }
        case TokenType::FloatLiteral: {
            try {
                return this->addExpression<float>(new ConstantFloat(std::stof(value)));
            } catch (const std::out_of_range&) {
                throw this->createError("Too big or too small number '" + value + "'", token);
            }
        }
        case TokenType::CharLiteral: {
            return this->addExpression<char>(new ConstantChar(value[0]));
        }
        case TokenType::BoolLiteral: {
            return this->addExpression<bool>(new ConstantBool(value == "true"));
        }
        case TokenType::LeftParen: {
            // the brackets start again from the weakest priority
            const ParsedExpression expression = this->parseExpression();
            this->expect(TokenType::RightParen, "')'");
            return expression;
        }
        default: {
            throw this->createError("Expected an expression", token);
        }
    }
}

ParsedExpression Parser::createBinary(const Token& operatorToken,
    const ParsedExpression& left, const ParsedExpression& right) {
    if (left.getType() != right.getType()) {
        throw this->createError("Different types around '" +
            operatorToken.getTokenValue() + "'", operatorToken);
    }

    switch (left.getType()) {
        case ParsedExpressionType::Int: {
            return this->createBinaryOfType<int>(operatorToken,
                left.getIntExpression(), right.getIntExpression());
        }
        case ParsedExpressionType::Float: {
            return this->createBinaryOfType<float>(operatorToken,
                left.getFloatExpression(), right.getFloatExpression());
        }
        case ParsedExpressionType::Char: {
            return this->createBinaryOfType<char>(operatorToken,
                left.getCharExpression(), right.getCharExpression());
        }
        case ParsedExpressionType::Bool: {
            return this->createBinaryOfType<bool>(operatorToken,
                left.getBoolExpression(), right.getBoolExpression());
        }
        default: {
            throw this->createError("Unknown type", operatorToken);
        }
    }
}

ParsedExpression Parser::createNegation(const Token& operatorToken,
    const ParsedExpression& operand) {
    switch (operand.getType()) {
        case ParsedExpressionType::Int: {
            return this->addExpression<int>(
                new UnaryExpressionNegation<int>(operand.getIntExpression()));
        }
        case ParsedExpressionType::Float: {
            return this->addExpression<float>(
                new UnaryExpressionNegation<float>(operand.getFloatExpression()));
        }
        default: {
            throw this->createError("'-' works only with numbers", operatorToken);
        }
    }
}

ParsedExpression Parser::createNot(const ParsedExpression& operand) {
    switch (operand.getType()) {
        case ParsedExpressionType::Int: {
            return this->addExpression<bool>(
                new UnaryExpressionNot<int>(operand.getIntExpression()));
        }
        case ParsedExpressionType::Float: {
            return this->addExpression<bool>(
                new UnaryExpressionNot<float>(operand.getFloatExpression()));
        }
        case ParsedExpressionType::Char: {
            return this->addExpression<bool>(
                new UnaryExpressionNot<char>(operand.getCharExpression()));
        }
        default: {
            return this->addExpression<bool>(
                new UnaryExpressionNot<bool>(operand.getBoolExpression()));
        }
    }
}

template <class T>
ParsedExpression Parser::createBinaryOfType(const Token& operatorToken,
    ExpressionBase<T>* left, ExpressionBase<T>* right) {
    // the comparisons work with every type and always return bool
    switch (operatorToken.getTokenType()) {
        case TokenType::Less: {
            return this->addExpression<bool>(new BinaryExpressionLess<T>(left, right));
        }
        case TokenType::LessEqual: {
            return this->addExpression<bool>(new BinaryExpressionLessEqual<T>(left, right));
        }
        case TokenType::Greater: {
            return this->addExpression<bool>(new BinaryExpressionGreater<T>(left, right));
        }
        case TokenType::GreaterEqual: {
            return this->addExpression<bool>(new BinaryExpressionGreaterEqual<T>(left, right));
        }
        case TokenType::Equal: {
            return this->addExpression<bool>(new BinaryExpressionEqual<T>(left, right));
        }
        case TokenType::NotEqual: {
            return this->addExpression<bool>(new BinaryExpressionNotEqual<T>(left, right));
        }
        default: {
            break;
        }
    }

    if constexpr (std::is_same<T, int>::value || std::is_same<T, float>::value) {
        switch (operatorToken.getTokenType()) {
            case TokenType::Plus: {
                return this->addExpression<T>(new BinaryExpressionAddition<T>(left, right));
            }
            case TokenType::Minus: {
                return this->addExpression<T>(new BinaryExpressionSubtraction<T>(left, right));
            }
            case TokenType::Star: {
                return this->addExpression<T>(new BinaryExpressionMultiplication<T>(left, right));
            }
            case TokenType::Slash: {
                return this->addExpression<T>(new BinaryExpressionDivision<T>(left, right));
            }
            default: {
                break;
            }
        }
    }
    throw this->createError("'" + operatorToken.getTokenValue() +
        "' works only with numbers", operatorToken);
}

template <class T>
ParsedExpression Parser::addExpression(ExpressionBase<T>* expression) {
    this->program.addExpression(expression);
    return ParsedExpression(expression);
}
