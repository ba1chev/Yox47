#include <utility>
#include <type_traits>

#include "src/parser/Parser.h"
#include "src/statement/break/Break.h"
#include "src/statement/block/Block.h"
#include "src/statement/return/Return.hpp"
#include "src/statement/continue/Continue.h"
#include "src/statement/loop/loop_for/LoopFor.h"
#include "src/statement/assignment/Assignment.hpp"
#include "src/statement/loop/loop_while/LoopWhile.h"
#include "src/statement/condition/condition_if/ConditionIf.h"
#include "src/expression/variable/variable_char/VariableChar.h"
#include "src/expression/constant/constant_char/ConstantChar.h"
#include "src/statement/function_declaration/parameter/Parameter.hpp"
#include "src/statement/condition/condition_if_else/ConditionIfElse.h"
#include "src/statement/condition/condition_switch/ConditionSwitch.hpp"
#include "src/statement/function_call_statement/FunctionCallStatement.hpp"
#include "src/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/expression/variable/variable_num/variable_float/VariableFloat.h"
#include "src/expression/constant/constant_num/constant_float/ConstantFloat.h"
#include "src/expression/unary_expression/unary_expression_not/UnaryExpressionNot.hpp"
#include "src/expression/unary_expression/unary_expression_cast/UnaryExpressionCast.hpp"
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


// choosing the pointer by its type, nullptr if the type is different
template <class T>
static ExpressionBase<T>* getExpressionOfType(const ParsedExpression& expression) {
    if constexpr (std::is_same<T, int>::value) {
        return expression.getIntExpression();
    } else if constexpr (std::is_same<T, float>::value) {
        return expression.getFloatExpression();
    } else if constexpr (std::is_same<T, char>::value) {
        return expression.getCharExpression();
    } else {
        return expression.getBoolExpression();
    }
}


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

bool Parser::isTypeNext() const {
    switch (this->peek().getTokenType()) {
        case TokenType::IntType:
        case TokenType::FloatType:
        case TokenType::CharType:
        case TokenType::BoolType:
        case TokenType::VoidType: {
            return true;
        }
        default: {
            return false;
        }
    }
}

ParsedExpressionType Parser::parseType() {
    const Token& token = this->advance();
    switch (token.getTokenType()) {
        case TokenType::IntType: {
            return ParsedExpressionType::Int;
        }
        case TokenType::FloatType: {
            return ParsedExpressionType::Float;
        }
        case TokenType::CharType: {
            return ParsedExpressionType::Char;
        }
        case TokenType::BoolType: {
            return ParsedExpressionType::Bool;
        }
        default: {
            // void_t is only a result of a function
            throw this->createError("Expected int_t, float_t, char_t or bool_t", token);
        }
    }
}

ParsedExpressionType Parser::parseReturnType() {
    if (this->peek().getTokenType() == TokenType::VoidType) {
        this->advance();
        return ParsedExpressionType::Void;
    }
    return this->parseType();
}

Program Parser::parse() {
    if (this->position != 0) {
        throw std::runtime_error("The parser can be used only once");
    }

    while (this->peek().getTokenType() != TokenType::EndOfFile) {
        this->parseFunctionHeader();
    }
    if (!this->findFunction("main")) {
        throw this->createError("There is no main function", this->peek());
    }
    for (size_t i = 0; i < this->functions.size(); i++) {
        this->parseFunctionBody(this->functions[i]);
    }
    return std::move(this->program);
}

void Parser::parseFunctionHeader() {
    this->expect(TokenType::Function, "func_t");
    const ParsedExpressionType returnType = this->parseReturnType();
    const Token& nameToken = this->expect(TokenType::Identifier, "a name");
    const std::string& name = nameToken.getTokenValue();
    if (this->findFunction(name)) {
        throw this->createError("The function '" + name + "' is already declared", nameToken);
    }

    const std::vector<SemanticSymbol> parameters = this->parseParameters();
    StatementBase* function = this->createFunction(returnType, parameters);
    if (name == "main") {
        if (returnType != ParsedExpressionType::Int || !parameters.empty()) {
            throw this->createError("main must return int_t and have no parameters", nameToken);
        }
        this->program.setMainFunction(static_cast<FunctionDeclaration<int>*>(function));
    }
    this->functions.push_back(ParsedFunction(name, returnType,
        parameters, function, this->position));
    this->skipFunctionBody();
}

std::vector<SemanticSymbol> Parser::parseParameters() {
    std::vector<SemanticSymbol> parameters;
    // used only to give an index to every parameter
    SemanticScope parametersScope;

    this->expect(TokenType::LeftParen, "'('");
    while (this->peek().getTokenType() != TokenType::RightParen) {
        if (!parameters.empty()) {
            this->expect(TokenType::Comma, "',' or ')'");
        }
        const Token& token = this->advance();
        if (token.getTokenType() != TokenType::Var && token.getTokenType() != TokenType::Const) {
            throw this->createError("Expected var or const", token);
        }
        const ParsedExpressionType type = this->parseType();
        const Token& nameToken = this->expect(TokenType::Identifier, "a name");
        const std::string& name = nameToken.getTokenValue();
        if (parametersScope.isDeclaredInBlock(name)) {
            throw this->createError("The name '" + name + "' is already declared", nameToken);
        }
        parametersScope.declare(name, type, token.getTokenType() == TokenType::Const);
        parameters.push_back(*parametersScope.find(name));
    }
    this->expect(TokenType::RightParen, "')'");
    return parameters;
}

void Parser::skipFunctionBody() {
    this->expect(TokenType::LeftBrace, "'{'");
    size_t openBraces = 1;
    while (openBraces > 0) {
        const Token& token = this->advance();
        if (token.getTokenType() == TokenType::LeftBrace) {
            openBraces += 1;
        } else if (token.getTokenType() == TokenType::RightBrace) {
            openBraces -= 1;
        } else if (token.getTokenType() == TokenType::EndOfFile) {
            throw this->createError("Expected '}'", token);
        }
    }
}

void Parser::parseFunctionBody(const ParsedFunction& function) {
    this->position = function.getBodyPosition();
    this->currentFunction = &function;
    // the names are in the same order as the values in the stack
    // first the parameters and then the place for the result
    this->scope = SemanticScope();
    for (size_t i = 0; i < function.getParameters().size(); i++) {
        const SemanticSymbol& parameter = function.getParameters()[i];
        this->scope.declare(parameter.getName(), parameter.getType(), parameter.getIsConstant());
    }
    if (function.getReturnType() != ParsedExpressionType::Void) {
        this->scope.declare("return", function.getReturnType(), true);
    }

    const HeterogeneousVector<StatementBase> body = this->parseBody();
    switch (function.getReturnType()) {
        case ParsedExpressionType::Int: {
            static_cast<FunctionDeclaration<int>*>(
                function.getFunction())->setFunctionBody(body);
            break;
        }
        case ParsedExpressionType::Float: {
            static_cast<FunctionDeclaration<float>*>(
                function.getFunction())->setFunctionBody(body);
            break;
        }
        case ParsedExpressionType::Char: {
            static_cast<FunctionDeclaration<char>*>(
                function.getFunction())->setFunctionBody(body);
            break;
        }
        case ParsedExpressionType::Bool: {
            static_cast<FunctionDeclaration<bool>*>(
                function.getFunction())->setFunctionBody(body);
            break;
        }
        default: {
            static_cast<FunctionDeclaration<void>*>(
                function.getFunction())->setFunctionBody(body);
            break;
        }
    }
}

HeterogeneousVector<StatementBase> Parser::parseBody() {
    HeterogeneousVector<StatementBase> statements;
    this->expect(TokenType::LeftBrace, "'{'");
    while (this->peek().getTokenType() != TokenType::RightBrace &&
        this->peek().getTokenType() != TokenType::EndOfFile) {
        statements.pushBack(this->parseStatement());
    }
    this->expect(TokenType::RightBrace, "'}'");
    return statements;
}

HeterogeneousVector<StatementBase> Parser::parseBlock() {
    this->scope.enterBlock();
    HeterogeneousVector<StatementBase> statements = this->parseBody();
    this->scope.leaveBlock();
    return statements;
}

StatementBase* Parser::parseStatement() {
    switch (this->peek().getTokenType()) {
        case TokenType::LeftBrace: {
            return new Block(this->parseBlock());
        }
        case TokenType::Var:
        case TokenType::Const: {
            return this->parseDeclaration();
        }
        case TokenType::Identifier: {
            // a name followed by ( is a call
            if (this->tokens[this->position + 1].getTokenType() == TokenType::LeftParen) {
                return this->parseCallStatement();
            }
            return this->parseAssignment(TokenType::Semicolon, "';'");
        }
        case TokenType::If: {
            return this->parseIf();
        }
        case TokenType::While: {
            return this->parseWhile();
        }
        case TokenType::For: {
            return this->parseFor();
        }
        case TokenType::Switch: {
            return this->parseSwitch();
        }
        case TokenType::Break: {
            return this->parseBreak();
        }
        case TokenType::Continue: {
            return this->parseContinue();
        }
        case TokenType::Return: {
            return this->parseReturn();
        }
        default: {
            throw this->createError("Expected a statement", this->peek());
        }
    }
}

StatementBase* Parser::parseDeclaration() {
    const bool isConstant = this->advance().getTokenType() == TokenType::Const;
    const ParsedExpressionType type = this->parseType();
    const Token& nameToken = this->expect(TokenType::Identifier, "a name");
    const std::string& name = nameToken.getTokenValue();
    if (this->scope.isDeclaredInBlock(name)) {
        throw this->createError("The name '" + name + "' is already declared", nameToken);
    }

    this->expect(TokenType::Assign, "'='");
    const ParsedExpression expression = this->parseExpression();
    this->expect(TokenType::Semicolon, "';'");
    // declaring after the expression so it cannot use the new name
    this->scope.declare(name, type, isConstant);
    return this->createAssignment(this->findSymbol(nameToken), expression, true);
}

StatementBase* Parser::parseAssignment(const TokenType endType, const std::string& end) {
    const Token& nameToken = this->advance();
    const SemanticSymbol& symbol = this->findSymbol(nameToken);
    if (symbol.getIsConstant()) {
        throw this->createError("Cannot change the constant '" +
            symbol.getName() + "'", nameToken);
    }

    const Token& operatorToken = this->advance();
    TokenType binaryType = TokenType::Assign;
    switch (operatorToken.getTokenType()) {
        case TokenType::Assign: {
            break;
        }
        case TokenType::PlusAssign: {
            binaryType = TokenType::Plus;
            break;
        }
        case TokenType::MinusAssign: {
            binaryType = TokenType::Minus;
            break;
        }
        case TokenType::StarAssign: {
            binaryType = TokenType::Star;
            break;
        }
        case TokenType::SlashAssign: {
            binaryType = TokenType::Slash;
            break;
        }
        default: {
            throw this->createError("Expected '='", operatorToken);
        }
    }

    ParsedExpression expression = this->parseExpression();
    if (binaryType != TokenType::Assign) {
        // a += 1 is the same as a = a + 1
        const Token binaryToken(binaryType, operatorToken.getTokenValue(),
            operatorToken.getRow(), operatorToken.getColumn());
        expression = this->createBinary(binaryToken,
            this->createVariable(symbol), expression);
    }
    this->expect(endType, end);
    return this->createAssignment(symbol, expression, false);
}

ExpressionBase<bool>* Parser::parseCondition() {
    return this->createCast(this->parseExpression(),
        ParsedExpressionType::Bool).getBoolExpression();
}

StatementBase* Parser::parseIf() {
    this->advance();
    this->expect(TokenType::LeftParen, "'('");
    ExpressionBase<bool>* condition = this->parseCondition();
    this->expect(TokenType::RightParen, "')'");
    const HeterogeneousVector<StatementBase> ifBody = this->parseBlock();
    if (this->peek().getTokenType() != TokenType::Else) {
        return new ConditionIf(condition, ifBody);
    }

    this->advance();
    HeterogeneousVector<StatementBase> elseBody;
    if (this->peek().getTokenType() == TokenType::If) {
        // else if is an if placed in the else body
        elseBody.pushBack(this->parseIf());
    } else {
        elseBody = this->parseBlock();
    }
    return new ConditionIfElse(condition, ifBody, elseBody);
}

StatementBase* Parser::parseWhile() {
    this->advance();
    this->expect(TokenType::LeftParen, "'('");
    ExpressionBase<bool>* condition = this->parseCondition();
    this->expect(TokenType::RightParen, "')'");
    return new LoopWhile(condition, this->parseLoopBody());
}

StatementBase* Parser::parseFor() {
    this->advance();
    this->expect(TokenType::LeftParen, "'('");
    // the declared variable is visible only in the loop
    this->scope.enterBlock();

    HeterogeneousVector<StatementBase> startStatements;
    if (this->peek().getTokenType() == TokenType::Identifier) {
        startStatements.pushBack(this->parseAssignment(TokenType::Semicolon, "';'"));
    } else if (this->peek().getTokenType() == TokenType::Var) {
        startStatements.pushBack(this->parseDeclaration());
    } else {
        throw this->createError("Expected var or a name", this->peek());
    }

    ExpressionBase<bool>* condition = this->parseCondition();
    this->expect(TokenType::Semicolon, "';'");

    if (this->peek().getTokenType() != TokenType::Identifier) {
        throw this->createError("Expected a name", this->peek());
    }
    HeterogeneousVector<StatementBase> iterativeStatements;
    iterativeStatements.pushBack(this->parseAssignment(TokenType::RightParen, "')'"));

    const HeterogeneousVector<StatementBase> loopBody = this->parseLoopBody();
    this->scope.leaveBlock();
    return new LoopFor(startStatements, condition, iterativeStatements, loopBody);
}

StatementBase* Parser::parseSwitch() {
    this->advance();
    this->expect(TokenType::LeftParen, "'('");
    const ParsedExpression expression = this->parseExpression();
    this->expect(TokenType::RightParen, "')'");

    switch (expression.getType()) {
        case ParsedExpressionType::Int: {
            return this->parseSwitchOfType<int>(expression.getIntExpression());
        }
        case ParsedExpressionType::Float: {
            return this->parseSwitchOfType<float>(expression.getFloatExpression());
        }
        case ParsedExpressionType::Char: {
            return this->parseSwitchOfType<char>(expression.getCharExpression());
        }
        default: {
            return this->parseSwitchOfType<bool>(expression.getBoolExpression());
        }
    }
}

template <class T>
StatementBase* Parser::parseSwitchOfType(ExpressionBase<T>* expressionToCompare) {
    HeterogeneousVector<ConditionSwitchCase<T>> cases;
    HeterogeneousVector<StatementBase> defaultBody;
    bool hasDefault = false;

    this->expect(TokenType::LeftBrace, "'{'");
    this->openSwitches += 1;
    while (this->peek().getTokenType() != TokenType::RightBrace) {
        const Token& token = this->advance();
        switch (token.getTokenType()) {
            case TokenType::Case: {
                const T value = this->parseCaseValue<T>();
                for (size_t i = 0; i < cases.getSize(); i++) {
                    if (cases[i].getValue() == value) {
                        throw this->createError("Duplicate case value", token);
                    }
                }
                this->expect(TokenType::Colon, "':'");
                cases.pushBack(new ConditionSwitchCase<T>(value, this->parseBlock()));
                break;
            }
            case TokenType::Default: {
                if (hasDefault) {
                    throw this->createError("Duplicate default", token);
                }
                hasDefault = true;
                this->expect(TokenType::Colon, "':'");
                defaultBody = this->parseBlock();
                break;
            }
            default: {
                throw this->createError("Expected case, default or '}'", token);
            }
        }
    }
    this->openSwitches -= 1;
    this->expect(TokenType::RightBrace, "'}'");
    return new ConditionSwitch<T>(expressionToCompare, cases, defaultBody);
}

template <class T>
T Parser::parseCaseValue() {
    const Token& token = this->peek();
    if (token.getTokenType() == TokenType::Minus) {
        this->advance();
    }
    switch (this->peek().getTokenType()) {
        case TokenType::IntLiteral:
        case TokenType::FloatLiteral:
        case TokenType::CharLiteral:
        case TokenType::BoolLiteral: {
            break;
        }
        default: {
            throw this->createError("Expected a value", this->peek());
        }
    }

    ParsedExpression value = this->parsePrimary();
    if (token.getTokenType() == TokenType::Minus) {
        value = this->createNegation(token, value);
    }
    const ExpressionBase<T>* expression = getExpressionOfType<T>(value);
    if (!expression) {
        throw this->createError("The case and the switch have different types", token);
    }
    // a constant value does not need any variables
    SemanticCallStack emptyStack;
    return expression->evaluate(emptyStack);
}

StatementBase* Parser::parseBreak() {
    const Token& token = this->advance();
    if (this->openLoops == 0 && this->openSwitches == 0) {
        throw this->createError("Break outside of a loop or a switch", token);
    }
    this->expect(TokenType::Semicolon, "';'");
    return new Break();
}

StatementBase* Parser::parseContinue() {
    const Token& token = this->advance();
    if (this->openLoops == 0) {
        throw this->createError("Continue outside of a loop", token);
    }
    this->expect(TokenType::Semicolon, "';'");
    return new Continue();
}

StatementBase* Parser::parseReturn() {
    const Token& token = this->advance();
    const bool isVoid = this->currentFunction->getReturnType() == ParsedExpressionType::Void;
    if (this->peek().getTokenType() == TokenType::Semicolon) {
        if (!isVoid) {
            throw this->createError("The function '" + this->currentFunction->getName() +
                "' must return a value", token);
        }
        this->advance();
        return new Return<void>();
    }
    if (isVoid) {
        throw this->createError("The function '" + this->currentFunction->getName() +
            "' cannot return a value", token);
    }

    const ParsedExpression expression = this->parseExpression();
    this->expect(TokenType::Semicolon, "';'");
    const SemanticSymbol& symbol = *this->scope.find("return");
    switch (symbol.getType()) {
        case ParsedExpressionType::Int: {
            return this->createReturnOfType<int>(symbol, expression);
        }
        case ParsedExpressionType::Float: {
            return this->createReturnOfType<float>(symbol, expression);
        }
        case ParsedExpressionType::Char: {
            return this->createReturnOfType<char>(symbol, expression);
        }
        default: {
            return this->createReturnOfType<bool>(symbol, expression);
        }
    }
}

StatementBase* Parser::parseCallStatement() {
    const Token& nameToken = this->advance();
    const ParsedFunction& function = this->findFunction(nameToken);
    const HeterogeneousVector<StatementBase> arguments =
        this->parseArguments(function, nameToken);
    this->expect(TokenType::Semicolon, "';'");

    switch (function.getReturnType()) {
        case ParsedExpressionType::Int: {
            return new FunctionCallStatement<int>(
                this->createCallOfType<int>(function, arguments));
        }
        case ParsedExpressionType::Float: {
            return new FunctionCallStatement<float>(
                this->createCallOfType<float>(function, arguments));
        }
        case ParsedExpressionType::Char: {
            return new FunctionCallStatement<char>(
                this->createCallOfType<char>(function, arguments));
        }
        case ParsedExpressionType::Bool: {
            return new FunctionCallStatement<bool>(
                this->createCallOfType<bool>(function, arguments));
        }
        default: {
            return new FunctionCallStatement<void>(
                this->createCallOfType<void>(function, arguments));
        }
    }
}

HeterogeneousVector<StatementBase> Parser::parseLoopBody() {
    this->openLoops += 1;
    HeterogeneousVector<StatementBase> loopBody = this->parseBlock();
    this->openLoops -= 1;
    return loopBody;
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
        case TokenType::Identifier: {
            if (this->peek().getTokenType() == TokenType::LeftParen) {
                return this->parseCall(token);
            }
            return this->createVariable(this->findSymbol(token));
        }
        case TokenType::LeftParen: {
            // a type in the brackets means a cast
            if (this->isTypeNext()) {
                const ParsedExpressionType newType = this->parseType();
                this->expect(TokenType::RightParen, "')'");
                return this->createCast(this->parseUnary(), newType);
            }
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

ParsedExpression Parser::parseCall(const Token& nameToken) {
    const ParsedFunction& function = this->findFunction(nameToken);
    if (function.getReturnType() == ParsedExpressionType::Void) {
        throw this->createError("The function '" + function.getName() +
            "' does not return a value", nameToken);
    }
    const HeterogeneousVector<StatementBase> arguments =
        this->parseArguments(function, nameToken);

    switch (function.getReturnType()) {
        case ParsedExpressionType::Int: {
            return ParsedExpression(this->createCallOfType<int>(function, arguments));
        }
        case ParsedExpressionType::Float: {
            return ParsedExpression(this->createCallOfType<float>(function, arguments));
        }
        case ParsedExpressionType::Char: {
            return ParsedExpression(this->createCallOfType<char>(function, arguments));
        }
        default: {
            return ParsedExpression(this->createCallOfType<bool>(function, arguments));
        }
    }
}

HeterogeneousVector<StatementBase> Parser::parseArguments(const ParsedFunction& function,
    const Token& nameToken) {
    std::vector<ParsedExpression> expressions;
    this->expect(TokenType::LeftParen, "'('");
    while (this->peek().getTokenType() != TokenType::RightParen) {
        if (!expressions.empty()) {
            this->expect(TokenType::Comma, "',' or ')'");
        }
        expressions.push_back(this->parseExpression());
    }
    this->expect(TokenType::RightParen, "')'");

    const std::vector<SemanticSymbol>& parameters = function.getParameters();
    if (expressions.size() != parameters.size()) {
        throw this->createError("The function '" + function.getName() + "' needs " +
            std::to_string(parameters.size()) + " arguments but has " +
            std::to_string(expressions.size()), nameToken);
    }
    HeterogeneousVector<StatementBase> arguments;
    for (size_t i = 0; i < parameters.size(); i++) {
        arguments.pushBack(this->createAssignment(parameters[i], expressions[i], true));
    }
    return arguments;
}

const ParsedFunction* Parser::findFunction(const std::string& name) const {
    for (size_t i = 0; i < this->functions.size(); i++) {
        if (this->functions[i].getName() == name) {
            return &this->functions[i];
        }
    }
    return nullptr;
}

const ParsedFunction& Parser::findFunction(const Token& nameToken) const {
    const ParsedFunction* function = this->findFunction(nameToken.getTokenValue());
    if (!function) {
        throw this->createError("Unknown function '" +
            nameToken.getTokenValue() + "'", nameToken);
    }
    return *function;
}

const SemanticSymbol& Parser::findSymbol(const Token& nameToken) const {
    const SemanticSymbol* symbol = this->scope.find(nameToken.getTokenValue());
    if (!symbol) {
        throw this->createError("Unknown name '" +
            nameToken.getTokenValue() + "'", nameToken);
    }
    return *symbol;
}

StatementBase* Parser::createFunction(const ParsedExpressionType returnType,
    const std::vector<SemanticSymbol>& parameters) {
    HeterogeneousVector<ParameterBase> functionParameters;
    for (size_t i = 0; i < parameters.size(); i++) {
        functionParameters.pushBack(this->createParameter(parameters[i]));
    }
    switch (returnType) {
        case ParsedExpressionType::Int: {
            return this->createFunctionOfType<int>(functionParameters);
        }
        case ParsedExpressionType::Float: {
            return this->createFunctionOfType<float>(functionParameters);
        }
        case ParsedExpressionType::Char: {
            return this->createFunctionOfType<char>(functionParameters);
        }
        case ParsedExpressionType::Bool: {
            return this->createFunctionOfType<bool>(functionParameters);
        }
        default: {
            return this->createFunctionOfType<void>(functionParameters);
        }
    }
}

template <class T>
StatementBase* Parser::createFunctionOfType(const HeterogeneousVector<ParameterBase>& parameters) {
    VariableBase<T>* returnVariable = nullptr;
    if constexpr (!std::is_void<T>::value) {
        // the type here is not used because T is already known
        returnVariable = this->createVariableOfType<T>(SemanticSymbol("return",
            ParsedExpressionType::Int, true, parameters.getSize()));
    }
    // the body is added later, when all functions are known
    StatementBase* function = new FunctionDeclaration<T>(parameters,
        HeterogeneousVector<StatementBase>(), returnVariable);
    this->program.addFunction(function);
    return function;
}

ParameterBase* Parser::createParameter(const SemanticSymbol& symbol) {
    switch (symbol.getType()) {
        case ParsedExpressionType::Int: {
            return new Parameter<int>(this->createVariableOfType<int>(symbol),
                symbol.getIsConstant());
        }
        case ParsedExpressionType::Float: {
            return new Parameter<float>(this->createVariableOfType<float>(symbol),
                symbol.getIsConstant());
        }
        case ParsedExpressionType::Char: {
            return new Parameter<char>(this->createVariableOfType<char>(symbol),
                symbol.getIsConstant());
        }
        default: {
            return new Parameter<bool>(this->createVariableOfType<bool>(symbol),
                symbol.getIsConstant());
        }
    }
}

template <class T>
FunctionCall<T>* Parser::createCallOfType(const ParsedFunction& function,
    const HeterogeneousVector<StatementBase>& arguments) {
    FunctionCall<T>* functionCall = new FunctionCall<T>(
        static_cast<FunctionDeclaration<T>*>(function.getFunction()), arguments);
    this->program.addExpression(functionCall);
    return functionCall;
}

template <class T>
StatementBase* Parser::createReturnOfType(const SemanticSymbol& symbol,
    const ParsedExpression& expression) {
    VariableBase<T>* returnVariable = this->createVariableOfType<T>(symbol);
    switch (expression.getType()) {
        case ParsedExpressionType::Int: {
            return new Return<T, int>(returnVariable, expression.getIntExpression());
        }
        case ParsedExpressionType::Float: {
            return new Return<T, float>(returnVariable, expression.getFloatExpression());
        }
        case ParsedExpressionType::Char: {
            return new Return<T, char>(returnVariable, expression.getCharExpression());
        }
        default: {
            return new Return<T, bool>(returnVariable, expression.getBoolExpression());
        }
    }
}

ParsedExpression Parser::createVariable(const SemanticSymbol& symbol) {
    switch (symbol.getType()) {
        case ParsedExpressionType::Int: {
            return ParsedExpression(this->createVariableOfType<int>(symbol));
        }
        case ParsedExpressionType::Float: {
            return ParsedExpression(this->createVariableOfType<float>(symbol));
        }
        case ParsedExpressionType::Char: {
            return ParsedExpression(this->createVariableOfType<char>(symbol));
        }
        default: {
            return ParsedExpression(this->createVariableOfType<bool>(symbol));
        }
    }
}

template <class T>
VariableBase<T>* Parser::createVariableOfType(const SemanticSymbol& symbol) {
    VariableBase<T>* variable = nullptr;
    if constexpr (std::is_same<T, int>::value) {
        variable = new VariableInt(symbol.getName(), symbol.getIndex());
    } else if constexpr (std::is_same<T, float>::value) {
        variable = new VariableFloat(symbol.getName(), symbol.getIndex());
    } else if constexpr (std::is_same<T, char>::value) {
        variable = new VariableChar(symbol.getName(), symbol.getIndex());
    } else {
        variable = new VariableBool(symbol.getName(), symbol.getIndex());
    }
    this->program.addExpression(variable);
    return variable;
}

StatementBase* Parser::createAssignment(const SemanticSymbol& symbol,
    const ParsedExpression& expression, const bool isDeclaration) {
    switch (symbol.getType()) {
        case ParsedExpressionType::Int: {
            return this->createAssignmentOfType<int>(
                this->createVariableOfType<int>(symbol), expression, isDeclaration);
        }
        case ParsedExpressionType::Float: {
            return this->createAssignmentOfType<float>(
                this->createVariableOfType<float>(symbol), expression, isDeclaration);
        }
        case ParsedExpressionType::Char: {
            return this->createAssignmentOfType<char>(
                this->createVariableOfType<char>(symbol), expression, isDeclaration);
        }
        default: {
            return this->createAssignmentOfType<bool>(
                this->createVariableOfType<bool>(symbol), expression, isDeclaration);
        }
    }
}

template <class T>
StatementBase* Parser::createAssignmentOfType(VariableBase<T>* variable,
    const ParsedExpression& expression, const bool isDeclaration) {
    switch (expression.getType()) {
        case ParsedExpressionType::Int: {
            return new Assignment<T, int>(variable,
                expression.getIntExpression(), isDeclaration);
        }
        case ParsedExpressionType::Float: {
            return new Assignment<T, float>(variable,
                expression.getFloatExpression(), isDeclaration);
        }
        case ParsedExpressionType::Char: {
            return new Assignment<T, char>(variable,
                expression.getCharExpression(), isDeclaration);
        }
        default: {
            return new Assignment<T, bool>(variable,
                expression.getBoolExpression(), isDeclaration);
        }
    }
}

ParsedExpression Parser::createBinary(const Token& operatorToken,
    const ParsedExpression& left, const ParsedExpression& right) {
    // float is stronger than int
    if (left.getType() == ParsedExpressionType::Int &&
        right.getType() == ParsedExpressionType::Float) {
        return this->createBinary(operatorToken,
            this->createCast(left, ParsedExpressionType::Float), right);
    }
    if (left.getType() == ParsedExpressionType::Float &&
        right.getType() == ParsedExpressionType::Int) {
        return this->createBinary(operatorToken,
            left, this->createCast(right, ParsedExpressionType::Float));
    }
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

ParsedExpression Parser::createCast(const ParsedExpression& operand,
    const ParsedExpressionType newType) {
    if (operand.getType() == newType) {
        return operand;
    }

    switch (operand.getType()) {
        case ParsedExpressionType::Int: {
            return this->createCastOfType<int>(operand.getIntExpression(), newType);
        }
        case ParsedExpressionType::Float: {
            return this->createCastOfType<float>(operand.getFloatExpression(), newType);
        }
        case ParsedExpressionType::Char: {
            return this->createCastOfType<char>(operand.getCharExpression(), newType);
        }
        default: {
            return this->createCastOfType<bool>(operand.getBoolExpression(), newType);
        }
    }
}

template <class T>
ParsedExpression Parser::createCastOfType(ExpressionBase<T>* operand,
    const ParsedExpressionType newType) {
    switch (newType) {
        case ParsedExpressionType::Int: {
            return this->addExpression<int>(new UnaryExpressionCast<T, int>(operand));
        }
        case ParsedExpressionType::Float: {
            return this->addExpression<float>(new UnaryExpressionCast<T, float>(operand));
        }
        case ParsedExpressionType::Char: {
            return this->addExpression<char>(new UnaryExpressionCast<T, char>(operand));
        }
        default: {
            return this->addExpression<bool>(new UnaryExpressionCast<T, bool>(operand));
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
