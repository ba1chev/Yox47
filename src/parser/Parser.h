#pragma once

#include <string>
#include <vector>
#include <cstddef>
#include <stdexcept>

#include "src/program/Program.h"
#include "src/lexer/token/Token.h"
#include "src/semantic/SemanticScope.h"
#include "src/statement/StatementBase.h"
#include "src/expression/variable/VariableBase.hpp"
#include "src/parser/parsed_expression/ParsedExpression.h"
#include "src/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class Parser {
private:
    std::vector<Token> tokens;
    // the index of the next token
    size_t position = 0;
    Program program;
    SemanticScope scope;

    const Token& peek() const;
    const Token& advance();
    // throwing an error if the next token is different
    const Token& expect(const TokenType tokenType, const std::string& expected);
    std::runtime_error createError(const std::string& message, const Token& token) const;

    bool isTypeNext() const;
    ParsedExpressionType parseType();

    // the caller owns the returned statement
    StatementBase* parseStatement();
    StatementBase* parseDeclaration();
    StatementBase* parseAssignment();
    // the statements between { and }
    HeterogeneousVector<StatementBase> parseBlock();

    // every method handles one priority
    // and calls the next one which is stronger
    ParsedExpression parseEquality();
    ParsedExpression parseComparison();
    ParsedExpression parseAddition();
    ParsedExpression parseMultiplication();
    ParsedExpression parseUnary();
    ParsedExpression parsePrimary();

    const SemanticSymbol& findSymbol(const Token& nameToken) const;
    ParsedExpression createVariable(const SemanticSymbol& symbol);
    StatementBase* createAssignment(const SemanticSymbol& symbol,
        const ParsedExpression& expression, const bool isDeclaration);
    ParsedExpression createBinary(const Token& operatorToken,
        const ParsedExpression& left, const ParsedExpression& right);
    ParsedExpression createNegation(const Token& operatorToken,
        const ParsedExpression& operand);
    ParsedExpression createNot(const ParsedExpression& operand);
    ParsedExpression createCast(const ParsedExpression& operand,
        const ParsedExpressionType newType);

    template <class T>
    StatementBase* createAssignmentOfType(VariableBase<T>* variable,
        const ParsedExpression& expression, const bool isDeclaration);
    template <class T>
    ParsedExpression createBinaryOfType(const Token& operatorToken,
        ExpressionBase<T>* left, ExpressionBase<T>* right);
    template <class T>
    ParsedExpression createCastOfType(ExpressionBase<T>* operand,
        const ParsedExpressionType newType);
    // giving the expression to the program
    template <class T>
    ParsedExpression addExpression(ExpressionBase<T>* expression);

public:
    Parser(const std::vector<Token>& tokens);

    // everything returned below uses expressions
    // which live as long as the parser
    ParsedExpression parseExpression();
    // reading statements until the end of the file
    HeterogeneousVector<StatementBase> parseStatements();
};
