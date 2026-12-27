#include <limits>
#include <utility>
#include <type_traits>

#include "src/lang/parser/Parser.h"
#include "src/lang/statement/break/Break.h"
#include "src/lang/statement/block/Block.h"
#include "src/lang/statement/return/Return.hpp"
#include "src/lang/statement/continue/Continue.h"
#include "src/lang/statement/loop/loop_for/LoopFor.h"
#include "src/lang/statement/stream_open/StreamOpen.h"
#include "src/lang/expression/struct_part/StructPart.h"
#include "src/lang/expression/struct_copy/StructCopy.h"
#include "src/lang/statement/assignment/Assignment.hpp"
#include "src/lang/expression/struct_value/StructValue.h"
#include "src/lang/statement/loop/loop_while/LoopWhile.h"
#include "src/lang/expression/stream/stream_is/StreamIs.h"
#include "src/lang/expression/stream/stream_os/StreamOs.h"
#include "src/lang/statement/condition/condition_if/ConditionIf.h"
#include "src/lang/statement/struct_declaration/StructDeclaration.h"
#include "src/lang/statement/array_declaration/ArrayDeclaration.hpp"
#include "src/lang/expression/variable/variable_char/VariableChar.h"
#include "src/lang/expression/constant/constant_char/ConstantChar.h"
#include "src/lang/expression/constant/constant_array/ConstantArray.h"
#include "src/lang/expression/variable/variable_array/VariableArray.h"
#include "src/lang/expression/struct_array_element/StructArrayElement.h"
#include "src/lang/expression/variable/variable_struct/VariableStruct.h"
#include "src/lang/expression/stream_expression/StreamExpressionCheck.h"
#include "src/lang/expression/variable/variable_stream/VariableStream.h"
#include "src/lang/statement/struct_initialization/StructInitialization.h"
#include "src/lang/expression/stream_expression/StreamExpressionInput.hpp"
#include "src/lang/statement/expression_statement/ExpressionStatement.hpp"
#include "src/lang/statement/function_declaration/parameter/Parameter.hpp"
#include "src/lang/expression/stream_expression/StreamExpressionOutput.hpp"
#include "src/lang/statement/condition/condition_if_else/ConditionIfElse.h"
#include "src/lang/statement/condition/condition_switch/ConditionSwitch.hpp"
#include "src/lang/statement/array_view_declaration/ArrayViewDeclaration.hpp"
#include "src/lang/statement/struct_array_declaration/StructArrayDeclaration.h"
#include "src/lang/statement/function_call_statement/FunctionCallStatement.hpp"
#include "src/lang/expression/variable/variable_num/variable_int/VariableInt.h"
#include "src/lang/expression/constant/constant_num/constant_int/ConstantInt.h"
#include "src/lang/expression/variable/variable_array_field/VariableArrayField.h"
#include "src/lang/expression/variable/variable_num/variable_size/VariableSize.h"
#include "src/lang/expression/constant/constant_num/constant_size/ConstantSize.h"
#include "src/lang/expression/variable/variable_num/variable_bool/VariableBool.h"
#include "src/lang/expression/constant/constant_num/constant_bool/ConstantBool.h"
#include "src/lang/expression/variable/variable_num/variable_float/VariableFloat.h"
#include "src/lang/expression/constant/constant_num/constant_float/ConstantFloat.h"
#include "src/lang/expression/binary_expression/binary_expression_or/BinaryExpressionOr.h"
#include "src/lang/expression/unary_expression/unary_expression_not/UnaryExpressionNot.hpp"
#include "src/lang/expression/binary_expression/binary_expression_and/BinaryExpressionAnd.h"
#include "src/lang/expression/unary_expression/unary_expression_cast/UnaryExpressionCast.hpp"
#include "src/lang/expression/binary_expression/binary_expression_less/BinaryExpressionLess.hpp"
#include "src/lang/expression/binary_expression/binary_expression_equal/BinaryExpressionEqual.hpp"
#include "src/lang/expression/binary_expression/binary_expression_modulo/BinaryExpressionModulo.hpp"
#include "src/lang/expression/unary_expression/unary_expression_negation/UnaryExpressionNegation.hpp"
#include "src/lang/expression/binary_expression/binary_expression_greater/BinaryExpressionGreater.hpp"
#include "src/lang/expression/binary_expression/binary_expression_addition/BinaryExpressionAddition.hpp"
#include "src/lang/expression/binary_expression/binary_expression_division/BinaryExpressionDivision.hpp"
#include "src/lang/expression/binary_expression/binary_expression_not_equal/BinaryExpressionNotEqual.hpp"
#include "src/lang/expression/binary_expression/binary_expression_less_equal/BinaryExpressionLessEqual.hpp"
#include "src/lang/expression/binary_expression/binary_expression_subtraction/BinaryExpressionSubtraction.hpp"
#include "src/lang/expression/binary_expression/binary_expression_greater_equal/BinaryExpressionGreaterEqual.hpp"
#include "src/lang/expression/binary_expression/binary_expression_multiplication/BinaryExpressionMultiplication.hpp"


// stopping a wrong size before the memory is over
static const size_t MAX_ARRAY_SIZE = 1000000;
// in bytes, also for a whole array of structures
static const size_t MAX_STRUCT_SIZE = 100000000;
// the hidden parameter where a returned structure is copied
// the brackets make it different from every name in the source code
static const std::string RESULT_NAME = "[result]";


// choosing the pointer by its type, nullptr if the type is different
template <class T>
static ExpressionBase<T>* getExpressionOfType(const ParsedExpression& expression) {
    if constexpr (std::is_same<T, int>::value) {
        return expression.getIntExpression();
    } else if constexpr (std::is_same<T, size_t>::value) {
        return expression.getSizeExpression();
    } else if constexpr (std::is_same<T, float>::value) {
        return expression.getFloatExpression();
    } else if constexpr (std::is_same<T, char>::value) {
        return expression.getCharExpression();
    } else {
        return expression.getBoolExpression();
    }
}

static bool isNumber(const ParsedExpressionType type) {
    return type == ParsedExpressionType::Char || type == ParsedExpressionType::Int ||
        type == ParsedExpressionType::Size || type == ParsedExpressionType::Float;
}

static bool isArithmetic(const TokenType type) {
    return type == TokenType::Plus || type == TokenType::Minus ||
        type == TokenType::Star || type == TokenType::Slash || type == TokenType::Percent;
}

// both types must be numbers, from the weakest: char, int, size_t, float
// two characters become int because the result may not be a character
static ParsedExpressionType getStrongerType(const ParsedExpressionType left,
    const ParsedExpressionType right) {
    if (left == ParsedExpressionType::Float || right == ParsedExpressionType::Float) {
        return ParsedExpressionType::Float;
    }
    if (left == ParsedExpressionType::Size || right == ParsedExpressionType::Size) {
        return ParsedExpressionType::Size;
    }
    return ParsedExpressionType::Int;
}

static bool isArray(const ParsedExpressionType type) {
    switch (type) {
        case ParsedExpressionType::IntArray:
        case ParsedExpressionType::SizeArray:
        case ParsedExpressionType::FloatArray:
        case ParsedExpressionType::CharArray:
        case ParsedExpressionType::BoolArray:
        case ParsedExpressionType::StructArray: {
            return true;
        }
        default: {
            return false;
        }
    }
}

static bool isStruct(const ParsedExpressionType type) {
    return type == ParsedExpressionType::Struct;
}

// these types have the name of the structure after them
static bool hasStructName(const ParsedExpressionType type) {
    return isStruct(type) || type == ParsedExpressionType::StructArray;
}

// {1, 2} and not a variable or a call
static bool isStructValues(const ParsedExpression& expression) {
    return isStruct(expression.getType()) && !expression.getStructExpression();
}

static bool isInputStream(const ParsedExpressionType type) {
    return type == ParsedExpressionType::Istream || type == ParsedExpressionType::Ifstream;
}

static bool isOutputStream(const ParsedExpressionType type) {
    return type == ParsedExpressionType::Ostream || type == ParsedExpressionType::Ofstream;
}

static bool isStream(const ParsedExpressionType type) {
    return isInputStream(type) || isOutputStream(type);
}

static bool isConsoleStream(const ParsedExpressionType type) {
    return type == ParsedExpressionType::Istream || type == ParsedExpressionType::Ostream;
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
        case TokenType::SizeType:
        case TokenType::FloatType:
        case TokenType::CharType:
        case TokenType::BoolType:
        case TokenType::VoidType:
        case TokenType::IstreamType:
        case TokenType::OstreamType:
        case TokenType::IfstreamType:
        case TokenType::OfstreamType:
        case TokenType::ArrayType:
        case TokenType::StructType: {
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
        case TokenType::SizeType: {
            return ParsedExpressionType::Size;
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
        case TokenType::IstreamType: {
            return ParsedExpressionType::Istream;
        }
        case TokenType::OstreamType: {
            return ParsedExpressionType::Ostream;
        }
        case TokenType::IfstreamType: {
            return ParsedExpressionType::Ifstream;
        }
        case TokenType::OfstreamType: {
            return ParsedExpressionType::Ofstream;
        }
        case TokenType::ArrayType: {
            return this->parseElementType();
        }
        case TokenType::StructType: {
            // the caller reads the name of the structure
            return ParsedExpressionType::Struct;
        }
        default: {
            // void_t is only a result of a function
            throw this->createError("Expected int_t, size_t, float_t, char_t, bool_t, "
                "istream_t, ostream_t, ifstream_t, ofstream_t, arr_t or struct_t", token);
        }
    }
}

ParsedExpressionType Parser::parseElementType() {
    const Token& token = this->advance();
    switch (token.getTokenType()) {
        case TokenType::IntType: {
            return ParsedExpressionType::IntArray;
        }
        case TokenType::SizeType: {
            return ParsedExpressionType::SizeArray;
        }
        case TokenType::FloatType: {
            return ParsedExpressionType::FloatArray;
        }
        case TokenType::CharType: {
            return ParsedExpressionType::CharArray;
        }
        case TokenType::BoolType: {
            return ParsedExpressionType::BoolArray;
        }
        case TokenType::StructType: {
            // the caller reads the name of the structure
            return ParsedExpressionType::StructArray;
        }
        default: {
            throw this->createError("An array can hold only int_t, size_t, float_t, "
                "char_t, bool_t or struct_t", token);
        }
    }
}

ParsedExpressionType Parser::parseReturnType() {
    if (this->peek().getTokenType() == TokenType::VoidType) {
        this->advance();
        return ParsedExpressionType::Void;
    }
    const Token& token = this->peek();
    const ParsedExpressionType type = this->parseType();
    if (isStream(type)) {
        throw this->createError("A function cannot return a stream", token);
    }
    if (isArray(type)) {
        throw this->createError("A function cannot return an array", token);
    }
    return type;
}

void Parser::checkConversion(const ParsedExpression& expression,
    const ParsedExpressionType newType, const Token& token,
    const ParsedStruct* structure) const {
    if (hasStructName(newType) && expression.getType() == newType) {
        if (expression.getStructure() != structure) {
            throw this->createError("Expected the structure '" + structure->getName() +
                "' and not '" + expression.getStructure()->getName() + "'", token);
        }
        return;
    }
    if (expression.getType() == newType) {
        return;
    }
    if (isStruct(expression.getType()) || isStruct(newType)) {
        throw this->createError("A structure cannot be converted to or from another type", token);
    }
    // only a number which is too big for int_t is read as size_t
    // but the result of sizeof can be small
    const ConstantSize* number = dynamic_cast<ConstantSize*>(expression.getSizeExpression());
    if ((newType == ParsedExpressionType::Int || newType == ParsedExpressionType::Char) &&
        number && number->getConstantValue() > size_t(std::numeric_limits<int>::max())) {
        throw this->createError("Too big number for this type", token);
    }
    // a file can be used as any other stream in the same direction
    if ((newType == ParsedExpressionType::Istream && isInputStream(expression.getType())) ||
        (newType == ParsedExpressionType::Ostream && isOutputStream(expression.getType()))) {
        return;
    }
    if (isArray(expression.getType()) || isArray(newType)) {
        throw this->createError("An array cannot be converted to or from another type", token);
    }
    if (isStream(expression.getType()) || isStream(newType)) {
        throw this->createError("A stream cannot be converted to or from another type", token);
    }
}

Program Parser::parse() {
    if (this->position != 0) {
        throw std::runtime_error("The parser can be used only once");
    }

    while (this->peek().getTokenType() != TokenType::EndOfFile) {
        if (this->peek().getTokenType() == TokenType::StructType) {
            this->parseStruct();
        } else {
            this->parseFunctionHeader();
        }
    }
    if (!this->findFunction("main")) {
        throw this->createError("There is no main function", this->peek());
    }
    for (size_t i = 0; i < this->functions.size(); i++) {
        this->parseFunctionBody(this->functions[i]);
    }
    return std::move(this->program);
}

const ParsedStruct* Parser::parseStructName() {
    const Token& nameToken = this->expect(TokenType::Identifier, "the name of a structure");
    for (const ParsedStruct& structure : this->structures) {
        if (structure.getName() == nameToken.getTokenValue()) {
            return &structure;
        }
    }
    throw this->createError("Unknown structure '" + nameToken.getTokenValue() + "'", nameToken);
}

void Parser::parseStruct() {
    this->advance();
    const Token& nameToken = this->expect(TokenType::Identifier, "a name");
    for (const ParsedStruct& structure : this->structures) {
        if (structure.getName() == nameToken.getTokenValue()) {
            throw this->createError("The structure '" + structure.getName() +
                "' is already declared", nameToken);
        }
    }

    ParsedStruct structure(nameToken.getTokenValue());
    this->expect(TokenType::LeftBrace, "'{'");
    while (this->peek().getTokenType() != TokenType::RightBrace) {
        this->parseStructField(structure);
    }
    this->advance();
    this->expect(TokenType::Semicolon, "';'");
    if (structure.getFields().empty()) {
        throw this->createError("A structure must have at least one field", nameToken);
    }
    // added at the end so it cannot be used in its own fields
    this->structures.push_back(structure);
}

void Parser::parseStructField(ParsedStruct& structure) {
    const Token& token = this->advance();
    if (token.getTokenType() != TokenType::Var && token.getTokenType() != TokenType::Const) {
        throw this->createError("Expected var, const or '}'", token);
    }
    const Token& typeToken = this->peek();
    const ParsedExpressionType type = this->parseType();
    if (isStream(type)) {
        throw this->createError("A stream cannot be a field", typeToken);
    }
    const ParsedStruct* fieldStructure = nullptr;
    if (hasStructName(type)) {
        fieldStructure = this->parseStructName();
    }
    const Token& nameToken = this->expect(TokenType::Identifier, "a name");
    if (structure.findField(nameToken.getTokenValue())) {
        throw this->createError("The field '" + nameToken.getTokenValue() +
            "' is already declared", nameToken);
    }

    std::vector<ParsedExpression> values;
    size_t arraySize = 0;
    if (isArray(type)) {
        arraySize = this->parseArraySize();
        this->expect(TokenType::Assign, "'='");
        values = this->parseArrayValues(getElementType(type), fieldStructure);
        arraySize = this->getArraySize(arraySize, values.size(), nameToken);
    } else if (!isStruct(type) || this->peek().getTokenType() != TokenType::Semicolon) {
        // without = a structure takes the first values of its own fields
        this->expect(TokenType::Assign, "'='");
        values.push_back(this->parseValue(type, fieldStructure));
    }
    this->expect(TokenType::Semicolon, "';'");
    structure.addField(ParsedField(nameToken.getTokenValue(), type, fieldStructure, arraySize,
        token.getTokenType() == TokenType::Const, values));
    this->checkStructSize(structure.getSize(), nameToken);
}

void Parser::checkStructSize(const size_t size, const Token& token) const {
    if (size > MAX_STRUCT_SIZE) {
        throw this->createError("The structures cannot be more than " +
            std::to_string(MAX_STRUCT_SIZE) + " bytes", token);
    }
}

void Parser::parseFunctionHeader() {
    this->expect(TokenType::Function, "func_t or struct_t");
    const ParsedExpressionType returnType = this->parseReturnType();
    const ParsedStruct* returnStructure = nullptr;
    if (isStruct(returnType)) {
        returnStructure = this->parseStructName();
    }
    const Token& nameToken = this->expect(TokenType::Identifier, "a name");
    const std::string& name = nameToken.getTokenValue();
    if (this->findFunction(name)) {
        throw this->createError("The function '" + name + "' is already declared", nameToken);
    }

    const std::vector<SemanticSymbol> parameters = this->parseParameters();
    StatementBase* function = this->createFunction(returnType, parameters);
    function->setPosition(nameToken.getRow(), nameToken.getColumn());
    if (name == "main") {
        if (returnType != ParsedExpressionType::Int || !parameters.empty()) {
            throw this->createError("main must return int_t and have no parameters", nameToken);
        }
        this->program.setMainFunction(static_cast<FunctionDeclaration<int>*>(function));
    }
    this->functions.push_back(ParsedFunction(name, returnType, returnStructure,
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
        const ParsedStruct* structure = nullptr;
        if (hasStructName(type)) {
            structure = this->parseStructName();
        }
        const Token& nameToken = this->expect(TokenType::Identifier, "a name");
        const std::string& name = nameToken.getTokenValue();
        if (parametersScope.isDeclaredInBlock(name)) {
            throw this->createError("The name '" + name + "' is already declared", nameToken);
        }
        parametersScope.declare(name, type, token.getTokenType() == TokenType::Const,
            structure);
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
        this->scope.declare(parameter.getName(), parameter.getType(),
            parameter.getIsConstant(), parameter.getStructure());
    }
    if (isStruct(function.getReturnType())) {
        this->scope.declare(RESULT_NAME, function.getReturnType(), false,
            function.getReturnStructure());
    }
    if (function.getReturnType() != ParsedExpressionType::Void) {
        this->scope.declare("return", function.getReturnType(), true,
            function.getReturnStructure());
    }

    const HeterogeneousVector<StatementBase> body = this->parseBody();
    switch (function.getReturnType()) {
        case ParsedExpressionType::Int: {
            static_cast<FunctionDeclaration<int>*>(
                function.getFunction())->setFunctionBody(body);
            break;
        }
        case ParsedExpressionType::Size: {
            static_cast<FunctionDeclaration<size_t>*>(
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
        case ParsedExpressionType::Struct: {
            static_cast<FunctionDeclaration<StructAddress>*>(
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
    // the hidden statements of this body must stay in it
    const HeterogeneousVector<StatementBase> outerStatements = this->takeHiddenStatements();
    HeterogeneousVector<StatementBase> statements;
    this->expect(TokenType::LeftBrace, "'{'");
    while (this->peek().getTokenType() != TokenType::RightBrace &&
        this->peek().getTokenType() != TokenType::EndOfFile) {
        StatementBase* statement = this->parseStatement();
        this->placeHiddenStatements(statements);
        statements.pushBack(statement);
    }
    this->expect(TokenType::RightBrace, "'}'");
    this->hiddenStatements = outerStatements;
    return statements;
}

HeterogeneousVector<StatementBase> Parser::parseBlock() {
    this->scope.enterBlock();
    HeterogeneousVector<StatementBase> statements = this->parseBody();
    this->scope.leaveBlock();
    return statements;
}

HeterogeneousVector<StatementBase> Parser::takeHiddenStatements() {
    const HeterogeneousVector<StatementBase> statements = this->hiddenStatements;
    this->hiddenStatements.clear();
    return statements;
}

void Parser::placeHiddenStatements(HeterogeneousVector<StatementBase>& statements) {
    for (size_t i = 0; i < this->hiddenStatements.getSize(); i++) {
        statements.pushBack(this->hiddenStatements[i]);
    }
    this->hiddenStatements.clear();
}

StatementBase* Parser::parseStatement() {
    const Token& token = this->peek();
    StatementBase* statement = this->parseStatementByToken();
    statement->setPosition(token.getRow(), token.getColumn());
    return statement;
}

StatementBase* Parser::parseStatementByToken() {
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
            // a name followed by << or >> is a stream
            if (this->tokens[this->position + 1].getTokenType() == TokenType::Output ||
                this->tokens[this->position + 1].getTokenType() == TokenType::Input) {
                return this->parseStreamStatement();
            }
            return this->parseAssignment(TokenType::Semicolon, "';'");
        }
        case TokenType::Cin:
        case TokenType::Cout: {
            return this->parseStreamStatement();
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
    const ParsedStruct* structure = nullptr;
    if (hasStructName(type)) {
        structure = this->parseStructName();
    }
    const Token& nameToken = this->expect(TokenType::Identifier, "a name");
    const std::string& name = nameToken.getTokenValue();
    if (this->scope.isDeclaredInBlock(name)) {
        throw this->createError("The name '" + name + "' is already declared", nameToken);
    }

    if (isStruct(type)) {
        return this->parseStructDeclaration(nameToken, structure, isConstant);
    }
    if (isArray(type)) {
        return this->parseArrayDeclaration(nameToken, type, structure, isConstant);
    }
    // a file is opened every time when the declaration is executed
    if (this->peek().getTokenType() == TokenType::Assign &&
        this->tokens[this->position + 1].getTokenType() == TokenType::Open) {
        this->advance();
        StatementBase* streamOpen = this->parseOpen(type);
        this->scope.declare(name, type, isConstant);
        return streamOpen;
    }

    const ParsedExpression expression = this->parseDeclarationValue(type);
    this->expect(TokenType::Semicolon, "';'");
    // declaring after the expression so it cannot use the new name
    this->scope.declare(name, type, isConstant);
    return this->createAssignment(this->findSymbol(nameToken), expression, true);
}

ParsedExpression Parser::parseDeclarationValue(const ParsedExpressionType type) {
    if (isConsoleStream(type) && this->peek().getTokenType() == TokenType::Semicolon) {
        return this->createConsoleStream(type);
    }
    this->expect(TokenType::Assign, "'='");
    const Token& valueToken = this->peek();
    const ParsedExpression expression = this->parseExpression();
    this->checkConversion(expression, type, valueToken);
    return expression;
}

StatementBase* Parser::parseStructDeclaration(const Token& nameToken,
    const ParsedStruct* structure, const bool isConstant) {
    const std::string& name = nameToken.getTokenValue();
    HeterogeneousVector<StatementBase> fieldValues;
    if (this->peek().getTokenType() == TokenType::Semicolon) {
        this->advance();
        this->scope.declare(name, ParsedExpressionType::Struct, isConstant, structure);
        this->addFieldValues(this->createVariableOfType<StructAddress>(
            this->findSymbol(nameToken)), 0, *structure, false, fieldValues);
        return new StructDeclaration(structure->getSize(), fieldValues);
    }

    this->expect(TokenType::Assign, "'=' or ';'");
    const ParsedExpression value = this->parseValue(ParsedExpressionType::Struct, structure);
    this->expect(TokenType::Semicolon, "';'");
    // declaring after the expression so it cannot use the new name
    this->scope.declare(name, ParsedExpressionType::Struct, isConstant, structure);
    ParsedPlace place;
    place.address = this->createVariableOfType<StructAddress>(this->findSymbol(nameToken));
    this->addStructValue(place, value, false, fieldValues);
    return new StructDeclaration(structure->getSize(), fieldValues);
}

StatementBase* Parser::parseOpen(const ParsedExpressionType type) {
    const Token& token = this->advance();
    if (!isStream(type) || isConsoleStream(type)) {
        throw this->createError("open works only with ifstream_t and ofstream_t", token);
    }
    StreamType streamType = StreamType::Ofs;
    if (isInputStream(type)) {
        streamType = StreamType::Ifs;
    }

    this->expect(TokenType::LeftParen, "'('");
    const Token& nameToken = this->peek();
    if (nameToken.getTokenType() == TokenType::StringLiteral) {
        this->advance();
        this->expect(TokenType::RightParen, "')'");
        this->expect(TokenType::Semicolon, "';'");
        return new StreamOpen(nameToken.getTokenValue(), streamType);
    }
    if (nameToken.getTokenType() != TokenType::Identifier) {
        throw this->createError("Expected a file name in quotes or an array of char_t",
            nameToken);
    }
    // the name can also be a field of a structure
    const ParsedExpression name = this->parsePostfix();
    this->expect(TokenType::RightParen, "')'");
    this->expect(TokenType::Semicolon, "';'");
    if (name.getType() != ParsedExpressionType::CharArray) {
        throw this->createError("The file name must be an array of char_t", nameToken);
    }
    return new StreamOpen(name.getArrayExpression(), streamType);
}

StatementBase* Parser::parseArrayDeclaration(const Token& nameToken,
    const ParsedExpressionType type, const ParsedStruct* structure, const bool isConstant) {
    const size_t parsedSize = this->parseArraySize();
    this->expect(TokenType::Assign, "'='");
    const std::vector<ParsedExpression> values =
        this->parseArrayValues(getElementType(type), structure);
    this->expect(TokenType::Semicolon, "';'");

    const size_t size = this->getArraySize(parsedSize, values.size(), nameToken);
    if (structure) {
        this->checkStructSize(size * structure->getSize(), nameToken);
    }
    // declaring after the values so they cannot use the new name
    this->scope.declare(nameToken.getTokenValue(), type, isConstant, structure, size);
    switch (type) {
        case ParsedExpressionType::IntArray: {
            return this->createArrayOfType<int>(size, values);
        }
        case ParsedExpressionType::SizeArray: {
            return this->createArrayOfType<size_t>(size, values);
        }
        case ParsedExpressionType::FloatArray: {
            return this->createArrayOfType<float>(size, values);
        }
        case ParsedExpressionType::CharArray: {
            return this->createArrayOfType<char>(size, values);
        }
        case ParsedExpressionType::StructArray: {
            return this->createStructArray(this->findSymbol(nameToken), values);
        }
        default: {
            return this->createArrayOfType<bool>(size, values);
        }
    }
}

size_t Parser::getArraySize(const size_t parsedSize, const size_t valuesCount,
    const Token& nameToken) const {
    size_t size = parsedSize;
    if (size == 0) {
        size = valuesCount;
    }
    if (size == 0) {
        throw this->createError("An array must have at least one element", nameToken);
    }
    if (valuesCount > size) {
        throw this->createError("The array '" + nameToken.getTokenValue() + "' has size " +
            std::to_string(size) + " but " + std::to_string(valuesCount) +
            " values", nameToken);
    }
    return size;
}

size_t Parser::parseArraySize() {
    this->expect(TokenType::LeftBracket, "'['");
    if (this->peek().getTokenType() == TokenType::RightBracket) {
        this->advance();
        return 0;
    }

    // the language is static so the size must be a number
    const Token& token = this->expect(TokenType::IntLiteral, "a number or ']'");
    size_t size = 0;
    try {
        size = std::stoull(token.getTokenValue());
    } catch (const std::out_of_range&) {
        size = MAX_ARRAY_SIZE + 1;
    }
    if (size == 0) {
        throw this->createError("An array must have at least one element", token);
    }
    if (size > MAX_ARRAY_SIZE) {
        throw this->createError("The size of an array cannot be more than " +
            std::to_string(MAX_ARRAY_SIZE), token);
    }
    this->expect(TokenType::RightBracket, "']'");
    return size;
}

std::vector<ParsedExpression> Parser::parseArrayValues(const ParsedExpressionType elementType,
    const ParsedStruct* structure) {
    std::vector<ParsedExpression> values;
    if (this->peek().getTokenType() == TokenType::StringLiteral) {
        const Token& token = this->advance();
        if (elementType != ParsedExpressionType::Char) {
            throw this->createError("Only an array of char_t can keep a text", token);
        }
        const std::string& text = token.getTokenValue();
        for (size_t i = 0; i < text.size(); i++) {
            values.push_back(this->addExpression<char>(new ConstantChar(text[i])));
        }
        return values;
    }

    this->expect(TokenType::LeftBrace, "'{'");
    while (this->peek().getTokenType() != TokenType::RightBrace) {
        if (!values.empty()) {
            this->expect(TokenType::Comma, "',' or '}'");
        }
        values.push_back(this->createCast(
            this->parseValue(elementType, structure), elementType));
    }
    this->advance();
    return values;
}

ParsedExpression Parser::parseStructValues(const ParsedStruct& structure) {
    this->expect(TokenType::LeftBrace, "'{'");
    this->structValues.push_back(structure);
    ParsedStruct& structValue = this->structValues.back();
    size_t count = 0;
    while (this->peek().getTokenType() != TokenType::RightBrace) {
        if (count > 0) {
            this->expect(TokenType::Comma, "',' or '}'");
        }
        const Token& valueToken = this->peek();
        if (count == structure.getFields().size()) {
            throw this->createError("Too many values for the structure '" +
                structure.getName() + "'", valueToken);
        }
        const ParsedField& field = structure.getFields()[count];
        std::vector<ParsedExpression> values;
        if (isArray(field.getType())) {
            values = this->parseArrayValues(getElementType(field.getType()),
                field.getStructure());
            this->getArraySize(field.getArraySize(), values.size(),
                Token(TokenType::Identifier, field.getName(),
                    valueToken.getRow(), valueToken.getColumn()));
        } else {
            values.push_back(this->parseValue(field.getType(), field.getStructure()));
        }
        structValue.setFieldValues(count, values);
        count += 1;
    }
    this->advance();
    ExpressionBase<StructAddress>* noExpression = nullptr;
    return ParsedExpression(noExpression, &structValue, false);
}

ParsedExpression Parser::parseValue(const ParsedExpressionType type,
    const ParsedStruct* structure) {
    const Token& valueToken = this->peek();
    if (isStruct(type) && valueToken.getTokenType() == TokenType::LeftBrace) {
        return this->parseStructValues(*structure);
    }
    const ParsedExpression value = this->parseExpression();
    this->checkConversion(value, type, valueToken, structure);
    return value;
}

StatementBase* Parser::parseAssignment(const TokenType endType, const std::string& end) {
    const Token& nameToken = this->advance();
    // a copy because a hidden variable can be declared after it
    const SemanticSymbol symbol = this->findSymbol(nameToken);
    if (symbol.getIsConstant()) {
        throw this->createError("Cannot change the constant '" +
            symbol.getName() + "'", nameToken);
    }
    if (isStream(symbol.getType())) {
        throw this->createError("Cannot change the stream '" +
            symbol.getName() + "'", nameToken);
    }
    const bool isElement = this->peek().getTokenType() == TokenType::LeftBracket;
    if (this->peek().getTokenType() == TokenType::Dot ||
        (isStruct(symbol.getType()) && !isElement) ||
        (symbol.getType() == ParsedExpressionType::StructArray && isElement)) {
        return this->parsePlaceAssignment(symbol, endType, end);
    }
    if (isElement) {
        return this->parseArrayAssignment(symbol, endType, end);
    }
    if (isArray(symbol.getType())) {
        throw this->createError("Only one element of the array '" +
            symbol.getName() + "' can be changed at a time", nameToken);
    }

    const Token& operatorToken = this->advance();
    const TokenType binaryType = this->getBinaryType(operatorToken);
    const Token& valueToken = this->peek();
    ParsedExpression expression = this->parseAssignedValue(operatorToken);
    this->checkConversion(expression, symbol.getType(), valueToken);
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

TokenType Parser::getBinaryType(const Token& operatorToken) const {
    switch (operatorToken.getTokenType()) {
        case TokenType::Assign: {
            return TokenType::Assign;
        }
        case TokenType::PlusAssign:
        case TokenType::Increment: {
            return TokenType::Plus;
        }
        case TokenType::MinusAssign:
        case TokenType::Decrement: {
            return TokenType::Minus;
        }
        case TokenType::StarAssign: {
            return TokenType::Star;
        }
        case TokenType::SlashAssign: {
            return TokenType::Slash;
        }
        case TokenType::PercentAssign: {
            return TokenType::Percent;
        }
        default: {
            throw this->createError("Expected '='", operatorToken);
        }
    }
}

ParsedExpression Parser::parseAssignedValue(const Token& operatorToken) {
    // a++ is the same as a += 1
    if (operatorToken.getTokenType() == TokenType::Increment ||
        operatorToken.getTokenType() == TokenType::Decrement) {
        return this->addExpression<int>(new ConstantInt(1));
    }
    return this->parseExpression();
}

StatementBase* Parser::parseArrayAssignment(const SemanticSymbol symbol,
    const TokenType endType, const std::string& end) {
    ExpressionBase<size_t>* index = this->parseArrayIndex(symbol.getName(), symbol.getType());
    const ParsedExpressionType elementType = getElementType(symbol.getType());
    const Token& operatorToken = this->advance();
    const TokenType binaryType = this->getBinaryType(operatorToken);
    if (binaryType == TokenType::Assign) {
        const Token& valueToken = this->peek();
        const ParsedExpression expression = this->parseExpression();
        this->checkConversion(expression, elementType, valueToken);
        this->expect(endType, end);
        return this->createElementAssignment(symbol, index, expression);
    }

    // a[f()] += 1 must call f only once, so the index
    // is kept in a hidden variable in its own block
    const HeterogeneousVector<StatementBase> outerStatements = this->takeHiddenStatements();
    this->scope.enterBlock();
    VariableBase<size_t>* hiddenIndex =
        this->declareHiddenVariable<size_t>("[index]", ParsedExpressionType::Size);

    const Token& valueToken = this->peek();
    ParsedExpression expression = this->parseAssignedValue(operatorToken);
    this->checkConversion(expression, elementType, valueToken);
    const Token binaryToken(binaryType, operatorToken.getTokenValue(),
        operatorToken.getRow(), operatorToken.getColumn());
    expression = this->createBinary(binaryToken,
        this->createElement(symbol, hiddenIndex), expression);
    this->expect(endType, end);
    this->scope.leaveBlock();

    HeterogeneousVector<StatementBase> statements;
    statements.pushBack(new Assignment<size_t>(hiddenIndex, index, true));
    this->placeHiddenStatements(statements);
    statements.pushBack(this->createElementAssignment(symbol, hiddenIndex, expression));
    this->hiddenStatements = outerStatements;
    return new Block(statements);
}

StatementBase* Parser::parsePlaceAssignment(const SemanticSymbol& symbol,
    const TokenType endType, const std::string& end) {
    const Token& nameToken = this->tokens[this->position - 1];
    const ParsedPlace place = this->parseSymbolPlace(symbol, true);
    if (isArray(place.type)) {
        throw this->createError("Only one element of the array '" +
            place.name + "' can be changed at a time", nameToken);
    }

    const Token& operatorToken = this->advance();
    const TokenType binaryType = this->getBinaryType(operatorToken);
    if (isStruct(place.type)) {
        if (place.structure->hasConstantField()) {
            throw this->createError("The structure '" + place.name +
                "' has a constant field and cannot be changed", nameToken);
        }
        StatementBase* structCopy = this->parseStructCopy(place, operatorToken);
        this->expect(endType, end);
        return structCopy;
    }
    if (binaryType == TokenType::Assign) {
        const Token& valueToken = this->peek();
        const ParsedExpression expression = this->parseExpression();
        this->checkConversion(expression, place.type, valueToken);
        this->expect(endType, end);
        return this->createPlaceAssignment(place, expression);
    }

    // a[f()].b += 1 must call f only once, so the address
    // is kept in a hidden variable in its own block
    const HeterogeneousVector<StatementBase> outerStatements = this->takeHiddenStatements();
    this->scope.enterBlock();
    ParsedPlace hiddenPlace = place;
    VariableBase<StructAddress>* hiddenAddress =
        this->declareHiddenVariable<StructAddress>("[address]", ParsedExpressionType::Struct);
    hiddenPlace.address = hiddenAddress;

    const Token& valueToken = this->peek();
    ParsedExpression expression = this->parseAssignedValue(operatorToken);
    this->checkConversion(expression, place.type, valueToken);
    const Token binaryToken(binaryType, operatorToken.getTokenValue(),
        operatorToken.getRow(), operatorToken.getColumn());
    expression = this->createBinary(binaryToken,
        this->createPlaceValue(hiddenPlace), expression);
    this->expect(endType, end);
    this->scope.leaveBlock();

    HeterogeneousVector<StatementBase> statements;
    statements.pushBack(new Assignment<StructAddress>(hiddenAddress, place.address, true));
    this->placeHiddenStatements(statements);
    statements.pushBack(this->createPlaceAssignment(hiddenPlace, expression));
    this->hiddenStatements = outerStatements;
    return new Block(statements);
}

StatementBase* Parser::parseStructCopy(const ParsedPlace& place, const Token& operatorToken) {
    if (operatorToken.getTokenType() != TokenType::Assign) {
        throw this->createError("'" + operatorToken.getTokenValue() +
            "' does not work with streams, arrays and structures", operatorToken);
    }
    const ParsedExpression value = this->parseValue(place.type, place.structure);
    return this->createStructCopyStatement(this->createPlaceAddress(place), value);
}

ExpressionBase<bool>* Parser::parseCondition() {
    const Token& token = this->peek();
    return this->convertToBool(this->parseExpression(), token).getBoolExpression();
}

ParsedExpression Parser::convertToBool(const ParsedExpression& expression, const Token& token) {
    // cin >> a can be checked but cin alone cannot
    if (isInputStream(expression.getType()) &&
        expression.getStreamExpression()->getExpessionType() == ExpressionType::StreamExpression) {
        return this->addExpression<bool>(
            new StreamExpressionCheck(expression.getStreamExpression()));
    }
    this->checkConversion(expression, ParsedExpressionType::Bool, token);
    return this->createCast(expression, ParsedExpressionType::Bool);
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
        elseBody.pushBack(this->parseStatement());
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

    // the hidden statements of the loop die together with it
    const HeterogeneousVector<StatementBase> outerStatements = this->takeHiddenStatements();
    HeterogeneousVector<StatementBase> startStatements;
    StatementBase* startStatement = nullptr;
    if (this->peek().getTokenType() == TokenType::Identifier) {
        startStatement = this->parseAssignment(TokenType::Semicolon, "';'");
    } else if (this->peek().getTokenType() == TokenType::Var) {
        startStatement = this->parseDeclaration();
    } else {
        throw this->createError("Expected var or a name", this->peek());
    }
    this->placeHiddenStatements(startStatements);
    startStatements.pushBack(startStatement);

    ExpressionBase<bool>* condition = this->parseCondition();
    this->expect(TokenType::Semicolon, "';'");

    if (this->peek().getTokenType() != TokenType::Identifier) {
        throw this->createError("Expected a name", this->peek());
    }
    const Token& iterativeToken = this->peek();
    StatementBase* iterativeStatement = this->parseAssignment(TokenType::RightParen, "')'");
    iterativeStatement->setPosition(iterativeToken.getRow(), iterativeToken.getColumn());
    HeterogeneousVector<StatementBase> iterativeStatements;
    iterativeStatements.pushBack(iterativeStatement);

    // needed by the condition and by the iterative statement
    this->placeHiddenStatements(startStatements);
    this->hiddenStatements = outerStatements;

    const HeterogeneousVector<StatementBase> loopBody = this->parseLoopBody();
    this->scope.leaveBlock();
    return new LoopFor(startStatements, condition, iterativeStatements, loopBody);
}

StatementBase* Parser::parseSwitch() {
    this->advance();
    this->expect(TokenType::LeftParen, "'('");
    const Token& valueToken = this->peek();
    const ParsedExpression expression = this->parseExpression();
    // a stream has no value to compare
    this->checkConversion(expression, ParsedExpressionType::Bool, valueToken);
    this->expect(TokenType::RightParen, "')'");

    switch (expression.getType()) {
        case ParsedExpressionType::Int: {
            return this->parseSwitchOfType<int>(expression.getIntExpression());
        }
        case ParsedExpressionType::Size: {
            return this->parseSwitchOfType<size_t>(expression.getSizeExpression());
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
    } else if (std::is_same<T, size_t>::value && value.getType() == ParsedExpressionType::Int) {
        // case 5 is written in the same way for int_t and size_t
        value = this->createCast(value, ParsedExpressionType::Size);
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

    const ParsedExpression expression = this->parseValue(
        this->currentFunction->getReturnType(), this->currentFunction->getReturnStructure());
    this->expect(TokenType::Semicolon, "';'");
    // a copy because a hidden variable can be declared after it
    const SemanticSymbol symbol = *this->scope.find("return");
    switch (symbol.getType()) {
        case ParsedExpressionType::Int: {
            return this->createReturnOfType<int>(symbol, expression);
        }
        case ParsedExpressionType::Size: {
            return this->createReturnOfType<size_t>(symbol, expression);
        }
        case ParsedExpressionType::Float: {
            return this->createReturnOfType<float>(symbol, expression);
        }
        case ParsedExpressionType::Char: {
            return this->createReturnOfType<char>(symbol, expression);
        }
        case ParsedExpressionType::Struct: {
            // the variables of the function die, so the result is
            // copied in the structure given by the caller
            return new Return<StructAddress>(
                this->createVariableOfType<StructAddress>(symbol),
                this->createStructCopy(this->createVariableOfType<StructAddress>(
                    *this->scope.find(RESULT_NAME)), expression));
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
        case ParsedExpressionType::Size: {
            return new FunctionCallStatement<size_t>(
                this->createCallOfType<size_t>(function, arguments));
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
        case ParsedExpressionType::Struct: {
            return new FunctionCallStatement<StructAddress>(
                this->createCallOfType<StructAddress>(function, arguments));
        }
        default: {
            return new FunctionCallStatement<void>(
                this->createCallOfType<void>(function, arguments));
        }
    }
}

StatementBase* Parser::parseStreamStatement() {
    const ParsedExpression expression = this->parseExpression();
    this->expect(TokenType::Semicolon, "';'");
    return new ExpressionStatement<const StreamBase*>(expression.getStreamExpression());
}

HeterogeneousVector<StatementBase> Parser::parseLoopBody() {
    this->openLoops += 1;
    HeterogeneousVector<StatementBase> loopBody = this->parseBlock();
    this->openLoops -= 1;
    return loopBody;
}

ParsedExpression Parser::parseExpression() {
    return this->parseOr();
}

ParsedExpression Parser::parseOr() {
    const Token& leftToken = this->peek();
    ParsedExpression left = this->parseAnd();
    while (this->peek().getTokenType() == TokenType::Or) {
        left = this->convertToBool(left, leftToken);
        this->advance();
        const Token& rightToken = this->peek();
        const ParsedExpression right = this->convertToBool(this->parseAnd(), rightToken);
        left = this->createLogical(TokenType::Or, left, right);
    }
    return left;
}

ParsedExpression Parser::parseAnd() {
    const Token& leftToken = this->peek();
    ParsedExpression left = this->parseEquality();
    while (this->peek().getTokenType() == TokenType::And) {
        left = this->convertToBool(left, leftToken);
        this->advance();
        const Token& rightToken = this->peek();
        const ParsedExpression right = this->convertToBool(this->parseEquality(), rightToken);
        left = this->createLogical(TokenType::And, left, right);
    }
    return left;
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
    ParsedExpression left = this->parseStream();
    while (this->peek().getTokenType() == TokenType::Less ||
        this->peek().getTokenType() == TokenType::LessEqual ||
        this->peek().getTokenType() == TokenType::Greater ||
        this->peek().getTokenType() == TokenType::GreaterEqual) {
        const Token& operatorToken = this->advance();
        left = this->createBinary(operatorToken, left, this->parseStream());
    }
    return left;
}

ParsedExpression Parser::parseStream() {
    ParsedExpression left = this->parseAddition();
    while (this->peek().getTokenType() == TokenType::Output ||
        this->peek().getTokenType() == TokenType::Input) {
        const Token& operatorToken = this->advance();
        if (operatorToken.getTokenType() == TokenType::Output) {
            left = this->createOutput(operatorToken, left);
        } else {
            left = this->createInput(operatorToken, left);
        }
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
        this->peek().getTokenType() == TokenType::Slash ||
        this->peek().getTokenType() == TokenType::Percent) {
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
        const Token& valueToken = this->peek();
        const ParsedExpression operand = this->parseUnary();
        return this->addExpression<bool>(new UnaryExpressionNot<bool>(
            this->convertToBool(operand, valueToken).getBoolExpression()));
    }
    return this->parsePostfix();
}

ParsedExpression Parser::parsePostfix() {
    const Token& token = this->peek();
    const ParsedExpression expression = this->parsePrimary();
    if (this->peek().getTokenType() != TokenType::Dot) {
        return expression;
    }
    return this->createPlaceValue(this->parsePlace(expression, token.getTokenValue(), false));
}

ParsedExpression Parser::parsePrimary() {
    const Token& token = this->advance();
    const std::string& value = token.getTokenValue();

    switch (token.getTokenType()) {
        case TokenType::IntLiteral: {
            try {
                return this->addExpression<int>(new ConstantInt(std::stoi(value)));
            } catch (const std::out_of_range&) {
                return this->createBigNumber(token);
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
        case TokenType::StringLiteral: {
            ConstantArray* text = new ConstantArray(value);
            this->program.addExpression(text);
            return ParsedExpression(text, ParsedExpressionType::CharArray, true);
        }
        case TokenType::Open: {
            throw this->createError("open can be used only when a stream is declared", token);
        }
        case TokenType::Cin: {
            return this->createConsoleStream(ParsedExpressionType::Istream);
        }
        case TokenType::Cout: {
            return this->createConsoleStream(ParsedExpressionType::Ostream);
        }
        case TokenType::Sizeof: {
            return this->parseSizeof();
        }
        case TokenType::Identifier: {
            if (this->peek().getTokenType() == TokenType::LeftParen) {
                return this->parseCall(token);
            }
            // a copy because a hidden variable can be declared after it
            const SemanticSymbol symbol = this->findSymbol(token);
            if (this->peek().getTokenType() == TokenType::LeftBracket) {
                if (symbol.getType() == ParsedExpressionType::StructArray) {
                    return this->createStructElement(symbol,
                        this->parseArrayIndex(symbol.getName(), symbol.getType()));
                }
                return this->createElement(symbol, this->parseArrayIndex(symbol.getName(), symbol.getType()));
            }
            return this->createVariable(symbol);
        }
        case TokenType::LeftParen: {
            // a type in the brackets means a cast
            if (this->isTypeNext()) {
                const ParsedExpressionType newType = this->parseType();
                if (isStruct(newType)) {
                    throw this->createError("Nothing can be casted to a structure", token);
                }
                this->expect(TokenType::RightParen, "')'");
                const ParsedExpression operand = this->parseUnary();
                this->checkConversion(operand, newType, token);
                if (isStream(newType)) {
                    return ParsedExpression(operand.getStreamExpression(), newType);
                }
                return this->createCast(operand, newType);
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

ParsedPlace Parser::parsePlace(const ParsedExpression& structure,
    const std::string& name, const bool isChanged) {
    ParsedPlace place;
    place.name = name;
    place.type = structure.getType();
    place.structure = structure.getStructure();
    place.address = structure.getStructExpression();
    place.isConstant = structure.getIsConstant();
    while (true) {
        if (this->peek().getTokenType() == TokenType::Dot) {
            this->parsePlaceField(place, isChanged);
        } else if (this->peek().getTokenType() == TokenType::LeftBracket) {
            this->parsePlaceElement(place);
        } else {
            return place;
        }
    }
}

void Parser::parsePlaceField(ParsedPlace& place, const bool isChanged) {
    const Token& token = this->advance();
    if (!isStruct(place.type)) {
        throw this->createError("'.' needs a structure on its left side", token);
    }
    const Token& nameToken = this->expect(TokenType::Identifier, "the name of a field");
    const ParsedField* field = place.structure->findField(nameToken.getTokenValue());
    if (!field) {
        throw this->createError("The structure '" + place.structure->getName() +
            "' has no field '" + nameToken.getTokenValue() + "'", nameToken);
    }
    if (field->getIsConstant() && isChanged) {
        throw this->createError("Cannot change the constant '" + field->getName() +
            "'", nameToken);
    }
    place.name = field->getName();
    place.type = field->getType();
    place.structure = field->getStructure();
    place.arraySize = field->getArraySize();
    place.offset += field->getOffset();
    // everything in a constant is a constant too
    if (field->getIsConstant()) {
        place.isConstant = true;
    }
}

void Parser::parsePlaceElement(ParsedPlace& place) {
    ExpressionBase<size_t>* index = this->parseArrayIndex(place.name, place.type);
    const ParsedExpressionType elementType = getElementType(place.type);
    StructPart* element = new StructPart(place.address, place.offset, index,
        place.arraySize, getTypeSize(elementType, place.structure));
    this->program.addExpression(element);
    place.address = element;
    place.offset = 0;
    place.type = elementType;
    place.arraySize = 0;
}

ParsedPlace Parser::parseSymbolPlace(const SemanticSymbol& symbol, const bool isChanged) {
    if (symbol.getType() == ParsedExpressionType::StructArray &&
        this->peek().getTokenType() == TokenType::LeftBracket) {
        return this->parsePlace(this->createStructElement(symbol,
            this->parseArrayIndex(symbol.getName(), symbol.getType())),
            symbol.getName(), isChanged);
    }
    return this->parsePlace(this->createVariable(symbol), symbol.getName(), isChanged);
}

ParsedExpression Parser::parseSizeof() {
    this->expect(TokenType::LeftParen, "'('");
    size_t size = 0;
    if (this->isTypeNext()) {
        size = this->parseSizeofType();
    } else {
        size = this->parseSizeofVariable();
    }
    this->expect(TokenType::RightParen, "')'");
    return this->addExpression<size_t>(new ConstantSize(size));
}

size_t Parser::parseSizeofType() {
    const Token& token = this->peek();
    const ParsedExpressionType type = this->parseType();
    if (isStruct(type)) {
        return this->parseStructName()->getSize();
    }
    // an array type has no count of elements
    const size_t size = getTypeSize(type);
    if (size == 0) {
        throw this->createError("sizeof does not work with this type", token);
    }
    return size;
}

size_t Parser::parseSizeofVariable() {
    const Token& nameToken = this->expect(TokenType::Identifier, "a type or a name");
    // a copy because a hidden variable can be declared after it
    const SemanticSymbol symbol = this->findSymbol(nameToken);
    ParsedExpressionType type = symbol.getType();
    const ParsedStruct* structure = symbol.getStructure();
    size_t arraySize = symbol.getArraySize();
    if (this->peek().getTokenType() == TokenType::Dot || isStruct(type) ||
        (type == ParsedExpressionType::StructArray &&
            this->peek().getTokenType() == TokenType::LeftBracket)) {
        const ParsedPlace place = this->parseSymbolPlace(symbol, false);
        type = place.type;
        structure = place.structure;
        arraySize = place.arraySize;
    } else if (this->peek().getTokenType() == TokenType::LeftBracket) {
        this->parseArrayIndex(symbol.getName(), type);
        type = getElementType(type);
    }

    if (isStream(type)) {
        throw this->createError("sizeof does not work with streams", nameToken);
    }
    if (!isArray(type)) {
        return getTypeSize(type, structure);
    }
    if (arraySize == 0) {
        throw this->createError("The size of the parameter '" + symbol.getName() +
            "' is not known", nameToken);
    }
    return arraySize * getTypeSize(getElementType(type), structure);
}

ExpressionBase<size_t>* Parser::parseArrayIndex(const std::string& name,
    const ParsedExpressionType type) {
    const Token& token = this->expect(TokenType::LeftBracket, "'['");
    if (!isArray(type)) {
        throw this->createError("'" + name + "' is not an array", token);
    }
    const Token& indexToken = this->peek();
    const ParsedExpression index = this->parseExpression();
    if (index.getType() != ParsedExpressionType::Int &&
        index.getType() != ParsedExpressionType::Size) {
        throw this->createError("The index must be int_t or size_t", indexToken);
    }
    this->expect(TokenType::RightBracket, "']'");
    // a negative index becomes a very big number
    // so it is outside of every array
    return this->createCast(index, ParsedExpressionType::Size).getSizeExpression();
}

ParsedExpression Parser::createBigNumber(const Token& token) {
    const std::string& value = token.getTokenValue();
    try {
        return this->addExpression<size_t>(new ConstantSize(std::stoull(value)));
    } catch (const std::out_of_range&) {
        throw this->createError("Too big number '" + value + "'", token);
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
        case ParsedExpressionType::Size: {
            return ParsedExpression(this->createCallOfType<size_t>(function, arguments));
        }
        case ParsedExpressionType::Float: {
            return ParsedExpression(this->createCallOfType<float>(function, arguments));
        }
        case ParsedExpressionType::Char: {
            return ParsedExpression(this->createCallOfType<char>(function, arguments));
        }
        case ParsedExpressionType::Struct: {
            return ParsedExpression(this->createCallOfType<StructAddress>(function, arguments),
                function.getReturnStructure(), false);
        }
        default: {
            return ParsedExpression(this->createCallOfType<bool>(function, arguments));
        }
    }
}

HeterogeneousVector<StatementBase> Parser::parseArguments(const ParsedFunction& function,
    const Token& nameToken) {
    const std::vector<SemanticSymbol>& parameters = function.getParameters();
    std::vector<ParsedExpression> expressions;
    // the first token of every argument
    std::vector<Token> valueTokens;
    this->expect(TokenType::LeftParen, "'('");
    while (this->peek().getTokenType() != TokenType::RightParen) {
        if (!expressions.empty()) {
            this->expect(TokenType::Comma, "',' or ')'");
        }
        const Token& valueToken = this->peek();
        const size_t index = expressions.size();
        valueTokens.push_back(valueToken);
        if (index < parameters.size() && isStruct(parameters[index].getType()) &&
            valueToken.getTokenType() == TokenType::LeftBrace) {
            // the first value of a field is used in many places
            if (!this->currentFunction) {
                throw this->createError("The values of a structure cannot be "
                    "given to a function here", valueToken);
            }
            const ParsedStruct* structure = parameters[index].getStructure();
            expressions.push_back(ParsedExpression(this->createStructValue(
                this->parseStructValues(*structure)), structure, false));
        } else {
            expressions.push_back(this->parseExpression());
        }
    }
    this->expect(TokenType::RightParen, "')'");

    if (expressions.size() != parameters.size()) {
        throw this->createError("The function '" + function.getName() + "' needs " +
            std::to_string(parameters.size()) + " arguments but has " +
            std::to_string(expressions.size()), nameToken);
    }
    HeterogeneousVector<StatementBase> arguments;
    for (size_t i = 0; i < parameters.size(); i++) {
        this->checkConversion(expressions[i], parameters[i].getType(), valueTokens[i],
            parameters[i].getStructure());
        // the function works with the same array or structure, not with a copy
        if (expressions[i].getIsConstant() && !parameters[i].getIsConstant()) {
            if (isStruct(expressions[i].getType())) {
                throw this->createError("A constant structure needs a constant parameter",
                    valueTokens[i]);
            }
            throw this->createError("A constant array needs a constant parameter",
                valueTokens[i]);
        }
        arguments.pushBack(this->createAssignment(parameters[i], expressions[i], true));
    }
    if (isStruct(function.getReturnType())) {
        arguments.pushBack(this->createHiddenArgument(function, nameToken));
    }
    return arguments;
}

StatementBase* Parser::createHiddenArgument(const ParsedFunction& function,
    const Token& nameToken) {
    // the first value of a field is used in many places
    if (!this->currentFunction) {
        throw this->createError("The function '" + function.getName() +
            "' cannot be called here because it returns a structure", nameToken);
    }
    this->hiddenCount += 1;
    const std::string name = "[result " + std::to_string(this->hiddenCount) + "]";
    this->scope.declare(name, ParsedExpressionType::Struct, false,
        function.getReturnStructure());
    StatementBase* declaration = new StructDeclaration(
        function.getReturnStructure()->getSize(), HeterogeneousVector<StatementBase>());
    declaration->setPosition(nameToken.getRow(), nameToken.getColumn());
    this->hiddenStatements.pushBack(declaration);

    VariableBase<StructAddress>* variable =
        this->createVariableOfType<StructAddress>(*this->scope.find(name));
    return new Assignment<StructAddress>(variable, variable, true);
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
    if (isStruct(returnType)) {
        functionParameters.pushBack(this->createParameter(SemanticSymbol(RESULT_NAME,
            returnType, false, parameters.size())));
    }
    switch (returnType) {
        case ParsedExpressionType::Int: {
            return this->createFunctionOfType<int>(functionParameters);
        }
        case ParsedExpressionType::Size: {
            return this->createFunctionOfType<size_t>(functionParameters);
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
        case ParsedExpressionType::Struct: {
            return this->createFunctionOfType<StructAddress>(functionParameters);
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
        case ParsedExpressionType::Size: {
            return new Parameter<size_t>(this->createVariableOfType<size_t>(symbol),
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
        case ParsedExpressionType::Istream:
        case ParsedExpressionType::Ostream:
        case ParsedExpressionType::Ifstream:
        case ParsedExpressionType::Ofstream: {
            return new Parameter<const StreamBase*>(
                this->createVariableOfType<const StreamBase*>(symbol), symbol.getIsConstant());
        }
        case ParsedExpressionType::IntArray:
        case ParsedExpressionType::SizeArray:
        case ParsedExpressionType::FloatArray:
        case ParsedExpressionType::CharArray:
        case ParsedExpressionType::BoolArray:
        case ParsedExpressionType::StructArray: {
            return new Parameter<SemanticArrayBase*>(
                this->createVariableOfType<SemanticArrayBase*>(symbol), symbol.getIsConstant());
        }
        case ParsedExpressionType::Struct: {
            return new Parameter<StructAddress>(
                this->createVariableOfType<StructAddress>(symbol), symbol.getIsConstant());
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
        case ParsedExpressionType::Size: {
            return new Return<T, size_t>(returnVariable, expression.getSizeExpression());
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
        case ParsedExpressionType::Size: {
            return ParsedExpression(this->createVariableOfType<size_t>(symbol));
        }
        case ParsedExpressionType::Float: {
            return ParsedExpression(this->createVariableOfType<float>(symbol));
        }
        case ParsedExpressionType::Char: {
            return ParsedExpression(this->createVariableOfType<char>(symbol));
        }
        case ParsedExpressionType::Istream:
        case ParsedExpressionType::Ostream:
        case ParsedExpressionType::Ifstream:
        case ParsedExpressionType::Ofstream: {
            return ParsedExpression(
                this->createVariableOfType<const StreamBase*>(symbol), symbol.getType());
        }
        case ParsedExpressionType::IntArray:
        case ParsedExpressionType::SizeArray:
        case ParsedExpressionType::FloatArray:
        case ParsedExpressionType::CharArray:
        case ParsedExpressionType::BoolArray:
        case ParsedExpressionType::StructArray: {
            return ParsedExpression(this->createVariableOfType<SemanticArrayBase*>(symbol),
                symbol.getType(), symbol.getIsConstant(), symbol.getStructure());
        }
        case ParsedExpressionType::Struct: {
            return ParsedExpression(this->createVariableOfType<StructAddress>(symbol),
                symbol.getStructure(), symbol.getIsConstant());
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
    } else if constexpr (std::is_same<T, size_t>::value) {
        variable = new VariableSize(symbol.getName(), symbol.getIndex());
    } else if constexpr (std::is_same<T, float>::value) {
        variable = new VariableFloat(symbol.getName(), symbol.getIndex());
    } else if constexpr (std::is_same<T, char>::value) {
        variable = new VariableChar(symbol.getName(), symbol.getIndex());
    } else if constexpr (std::is_same<T, SemanticArrayBase*>::value) {
        variable = new VariableArray(symbol.getName(), symbol.getIndex());
    } else if constexpr (std::is_same<T, StructAddress>::value) {
        variable = new VariableStruct(symbol.getName(), symbol.getIndex());
    } else if constexpr (std::is_same<T, const StreamBase*>::value) {
        variable = new VariableStream(symbol.getName(), symbol.getIndex());
    } else {
        variable = new VariableBool(symbol.getName(), symbol.getIndex());
    }
    this->program.addExpression(variable);
    return variable;
}

template <class T>
VariableBase<T>* Parser::declareHiddenVariable(const std::string& name,
    const ParsedExpressionType type) {
    this->scope.declare(name, type, true);
    return this->createVariableOfType<T>(*this->scope.find(name));
}

ParsedExpression Parser::createElement(const SemanticSymbol& symbol,
    ExpressionBase<size_t>* index) {
    switch (symbol.getType()) {
        case ParsedExpressionType::IntArray: {
            return ParsedExpression(this->createElementOfType<int>(symbol, index));
        }
        case ParsedExpressionType::SizeArray: {
            return ParsedExpression(this->createElementOfType<size_t>(symbol, index));
        }
        case ParsedExpressionType::FloatArray: {
            return ParsedExpression(this->createElementOfType<float>(symbol, index));
        }
        case ParsedExpressionType::CharArray: {
            return ParsedExpression(this->createElementOfType<char>(symbol, index));
        }
        default: {
            return ParsedExpression(this->createElementOfType<bool>(symbol, index));
        }
    }
}

template <class T>
VariableArrayElement<T>* Parser::createElementOfType(const SemanticSymbol& symbol,
    ExpressionBase<size_t>* index) {
    VariableArrayElement<T>* element = new VariableArrayElement<T>(
        symbol.getName(), symbol.getIndex(), index);
    this->program.addExpression(element);
    return element;
}

ParsedExpression Parser::createStructElement(const SemanticSymbol& symbol,
    ExpressionBase<size_t>* index) {
    StructArrayElement* element = new StructArrayElement(
        this->createVariableOfType<SemanticArrayBase*>(symbol), index,
        symbol.getStructure()->getSize());
    this->program.addExpression(element);
    return ParsedExpression(element, symbol.getStructure(), symbol.getIsConstant());
}

ParsedExpression Parser::createPlaceValue(const ParsedPlace& place) {
    if (isStruct(place.type)) {
        return ParsedExpression(this->createPlaceAddress(place),
            place.structure, place.isConstant);
    }
    if (isArray(place.type)) {
        return this->createArrayView(place);
    }
    switch (place.type) {
        case ParsedExpressionType::Int: {
            return ParsedExpression(this->createFieldOfType<int>(place));
        }
        case ParsedExpressionType::Size: {
            return ParsedExpression(this->createFieldOfType<size_t>(place));
        }
        case ParsedExpressionType::Float: {
            return ParsedExpression(this->createFieldOfType<float>(place));
        }
        case ParsedExpressionType::Char: {
            return ParsedExpression(this->createFieldOfType<char>(place));
        }
        default: {
            return ParsedExpression(this->createFieldOfType<bool>(place));
        }
    }
}

template <class T>
VariableStructField<T>* Parser::createFieldOfType(const ParsedPlace& place) {
    VariableStructField<T>* field = new VariableStructField<T>(
        place.name, place.offset, place.address);
    this->program.addExpression(field);
    return field;
}

ExpressionBase<StructAddress>* Parser::createPlaceAddress(const ParsedPlace& place) {
    if (place.offset == 0) {
        return place.address;
    }
    StructPart* part = new StructPart(place.address, place.offset);
    this->program.addExpression(part);
    return part;
}

ParsedExpression Parser::createArrayView(const ParsedPlace& place) {
    this->hiddenCount += 1;
    const std::string name = "[array " + std::to_string(this->hiddenCount) + "]";
    this->scope.declare(name, place.type, place.isConstant, place.structure, place.arraySize);
    this->hiddenStatements.pushBack(this->createArrayViewStatement(place));
    VariableArrayField* array = new VariableArrayField(place.name,
        this->scope.find(name)->getIndex(), place.address, place.offset, place.arraySize);
    this->program.addExpression(array);
    return ParsedExpression(array, place.type, place.isConstant, place.structure);
}

StatementBase* Parser::createArrayViewStatement(const ParsedPlace& place) {
    const size_t elementSize = getTypeSize(getElementType(place.type), place.structure);
    switch (place.type) {
        case ParsedExpressionType::IntArray: {
            return new ArrayViewDeclaration<int>(place.arraySize, elementSize);
        }
        case ParsedExpressionType::SizeArray: {
            return new ArrayViewDeclaration<size_t>(place.arraySize, elementSize);
        }
        case ParsedExpressionType::FloatArray: {
            return new ArrayViewDeclaration<float>(place.arraySize, elementSize);
        }
        case ParsedExpressionType::CharArray: {
            return new ArrayViewDeclaration<char>(place.arraySize, elementSize);
        }
        case ParsedExpressionType::StructArray: {
            return new ArrayViewDeclaration<StructAddress>(place.arraySize, elementSize);
        }
        default: {
            return new ArrayViewDeclaration<bool>(place.arraySize, elementSize);
        }
    }
}

StatementBase* Parser::createPlaceAssignment(const ParsedPlace& place,
    const ParsedExpression& expression) {
    switch (place.type) {
        case ParsedExpressionType::Int: {
            return this->createAssignmentOfType<int>(
                this->createFieldOfType<int>(place), expression, false);
        }
        case ParsedExpressionType::Size: {
            return this->createAssignmentOfType<size_t>(
                this->createFieldOfType<size_t>(place), expression, false);
        }
        case ParsedExpressionType::Float: {
            return this->createAssignmentOfType<float>(
                this->createFieldOfType<float>(place), expression, false);
        }
        case ParsedExpressionType::Char: {
            return this->createAssignmentOfType<char>(
                this->createFieldOfType<char>(place), expression, false);
        }
        default: {
            return this->createAssignmentOfType<bool>(
                this->createFieldOfType<bool>(place), expression, false);
        }
    }
}

ExpressionBase<StructAddress>* Parser::createStructCopy(
    ExpressionBase<StructAddress>* destination, const ParsedExpression& source) {
    ExpressionBase<StructAddress>* sourceExpression = source.getStructExpression();
    if (isStructValues(source)) {
        sourceExpression = this->createStructValue(source);
    }
    StructCopy* structCopy = new StructCopy(destination,
        sourceExpression, source.getStructure()->getSize());
    this->program.addExpression(structCopy);
    return structCopy;
}

StatementBase* Parser::createStructCopyStatement(
    ExpressionBase<StructAddress>* destination, const ParsedExpression& source) {
    return new ExpressionStatement<StructAddress>(
        this->createStructCopy(destination, source));
}

ExpressionBase<StructAddress>* Parser::createStructValue(const ParsedExpression& values) {
    const ParsedStruct& structure = *values.getStructure();
    this->hiddenCount += 1;
    this->hiddenStatements.pushBack(new StructDeclaration(
        structure.getSize(), HeterogeneousVector<StatementBase>()));
    VariableBase<StructAddress>* variable = this->declareHiddenVariable<StructAddress>(
        "[value " + std::to_string(this->hiddenCount) + "]", ParsedExpressionType::Struct);

    HeterogeneousVector<StatementBase> fieldValues;
    this->addFieldValues(variable, 0, structure, true, fieldValues);
    StructValue* structValue = new StructValue(variable, structure.getSize(), fieldValues);
    this->program.addExpression(structValue);
    return structValue;
}

void Parser::addFieldValues(ExpressionBase<StructAddress>* address, const size_t offset,
    const ParsedStruct& structure, const bool isInExpression,
    HeterogeneousVector<StatementBase>& statements) {
    for (size_t i = 0; i < structure.getFields().size(); i++) {
        const ParsedField& field = structure.getFields()[i];
        ParsedPlace place;
        place.name = field.getName();
        place.type = field.getType();
        place.structure = field.getStructure();
        place.address = address;
        place.offset = offset + field.getOffset();
        const std::vector<ParsedExpression>& values = field.getValues();
        if (isStruct(place.type) && values.empty()) {
            this->addFieldValues(address, place.offset, *place.structure,
                isInExpression, statements);
            continue;
        }
        if (hasStructName(place.type)) {
            for (size_t j = 0; j < values.size(); j++) {
                this->addStructValue(place, values[j], isInExpression, statements);
                place.offset += place.structure->getSize();
            }
            // the other elements take the first values of their fields
            if (values.size() < field.getArraySize()) {
                statements.pushBack(this->createStructInitialization(
                    this->createPlaceAddress(place), field.getArraySize() - values.size(),
                    *place.structure, isInExpression));
            }
            continue;
        }

        if (isArray(place.type)) {
            place.type = getElementType(place.type);
        }
        // the elements without a value stay zero
        for (size_t j = 0; j < values.size(); j++) {
            statements.pushBack(this->createPlaceAssignment(place, values[j]));
            place.offset += getTypeSize(place.type);
        }
    }
}

void Parser::addStructValue(const ParsedPlace& place, const ParsedExpression& value,
    const bool isInExpression, HeterogeneousVector<StatementBase>& statements) {
    if (isStructValues(value)) {
        this->addFieldValues(place.address, place.offset, *value.getStructure(),
            isInExpression, statements);
        return;
    }
    statements.pushBack(this->createStructCopyStatement(
        this->createPlaceAddress(place), value));
}

StatementBase* Parser::createStructInitialization(ExpressionBase<StructAddress>* firstStruct,
    const size_t count, const ParsedStruct& structure, const bool isInExpression) {
    std::string number = "";
    if (isInExpression) {
        this->hiddenCount += 1;
        number = " " + std::to_string(this->hiddenCount);
    } else {
        this->scope.enterBlock();
    }
    VariableBase<StructAddress>* current = this->declareHiddenVariable<StructAddress>(
        "[current" + number + "]", ParsedExpressionType::Struct);
    VariableBase<StructAddress>* end = this->declareHiddenVariable<StructAddress>(
        "[end" + number + "]", ParsedExpressionType::Struct);
    if (isInExpression) {
        // these are only the first values, the statement changes them
        this->hiddenStatements.pushBack(
            new Assignment<StructAddress>(current, firstStruct, true));
        this->hiddenStatements.pushBack(
            new Assignment<StructAddress>(end, firstStruct, true));
    }
    HeterogeneousVector<StatementBase> fieldValues;
    this->addFieldValues(current, 0, structure, isInExpression, fieldValues);
    if (!isInExpression) {
        this->scope.leaveBlock();
    }
    return new StructInitialization(firstStruct, current, end,
        count, structure.getSize(), !isInExpression, fieldValues);
}

StatementBase* Parser::createStructArray(const SemanticSymbol symbol,
    const std::vector<ParsedExpression>& values) {
    HeterogeneousVector<StatementBase> elementValues;
    for (size_t i = 0; i < values.size(); i++) {
        ExpressionBase<size_t>* index =
            this->addExpression<size_t>(new ConstantSize(i)).getSizeExpression();
        ParsedPlace place;
        place.address = this->createStructElement(symbol, index).getStructExpression();
        this->addStructValue(place, values[i], false, elementValues);
    }
    // the other elements take the first values of the fields
    if (values.size() < symbol.getArraySize()) {
        ExpressionBase<size_t>* index =
            this->addExpression<size_t>(new ConstantSize(values.size())).getSizeExpression();
        elementValues.pushBack(this->createStructInitialization(
            this->createStructElement(symbol, index).getStructExpression(),
            symbol.getArraySize() - values.size(), *symbol.getStructure(), false));
    }
    return new StructArrayDeclaration(symbol.getArraySize(),
        symbol.getStructure()->getSize(), elementValues);
}

template <class T>
StatementBase* Parser::createArrayOfType(const size_t size,
    const std::vector<ParsedExpression>& values) {
    std::vector<ExpressionBase<T>*> elements;
    for (size_t i = 0; i < values.size(); i++) {
        elements.push_back(getExpressionOfType<T>(values[i]));
    }
    return new ArrayDeclaration<T>(size, elements);
}

StatementBase* Parser::createElementAssignment(const SemanticSymbol& symbol,
    ExpressionBase<size_t>* index, const ParsedExpression& expression) {
    switch (symbol.getType()) {
        case ParsedExpressionType::IntArray: {
            return this->createAssignmentOfType<int>(
                this->createElementOfType<int>(symbol, index), expression, false);
        }
        case ParsedExpressionType::SizeArray: {
            return this->createAssignmentOfType<size_t>(
                this->createElementOfType<size_t>(symbol, index), expression, false);
        }
        case ParsedExpressionType::FloatArray: {
            return this->createAssignmentOfType<float>(
                this->createElementOfType<float>(symbol, index), expression, false);
        }
        case ParsedExpressionType::CharArray: {
            return this->createAssignmentOfType<char>(
                this->createElementOfType<char>(symbol, index), expression, false);
        }
        default: {
            return this->createAssignmentOfType<bool>(
                this->createElementOfType<bool>(symbol, index), expression, false);
        }
    }
}

StatementBase* Parser::createAssignment(const SemanticSymbol& symbol,
    const ParsedExpression& expression, const bool isDeclaration) {
    switch (symbol.getType()) {
        case ParsedExpressionType::Int: {
            return this->createAssignmentOfType<int>(
                this->createVariableOfType<int>(symbol), expression, isDeclaration);
        }
        case ParsedExpressionType::Size: {
            return this->createAssignmentOfType<size_t>(
                this->createVariableOfType<size_t>(symbol), expression, isDeclaration);
        }
        case ParsedExpressionType::Float: {
            return this->createAssignmentOfType<float>(
                this->createVariableOfType<float>(symbol), expression, isDeclaration);
        }
        case ParsedExpressionType::Char: {
            return this->createAssignmentOfType<char>(
                this->createVariableOfType<char>(symbol), expression, isDeclaration);
        }
        case ParsedExpressionType::Istream:
        case ParsedExpressionType::Ostream:
        case ParsedExpressionType::Ifstream:
        case ParsedExpressionType::Ofstream: {
            return new Assignment<const StreamBase*>(
                this->createVariableOfType<const StreamBase*>(symbol),
                expression.getStreamExpression(), isDeclaration);
        }
        case ParsedExpressionType::IntArray:
        case ParsedExpressionType::SizeArray:
        case ParsedExpressionType::FloatArray:
        case ParsedExpressionType::CharArray:
        case ParsedExpressionType::BoolArray:
        case ParsedExpressionType::StructArray: {
            // only a parameter can point to an array of another function
            return new Assignment<SemanticArrayBase*>(
                this->createVariableOfType<SemanticArrayBase*>(symbol),
                expression.getArrayExpression(), isDeclaration);
        }
        case ParsedExpressionType::Struct: {
            // only a parameter can point to a structure of another function
            return new Assignment<StructAddress>(
                this->createVariableOfType<StructAddress>(symbol),
                expression.getStructExpression(), isDeclaration);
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
        case ParsedExpressionType::Size: {
            return new Assignment<T, size_t>(variable,
                expression.getSizeExpression(), isDeclaration);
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
    // the weaker number is casted to the type of the stronger one
    // two characters are only compared without a cast
    const bool isCastNeeded = left.getType() != right.getType() ||
        (left.getType() == ParsedExpressionType::Char &&
            isArithmetic(operatorToken.getTokenType()));
    if (isCastNeeded && isNumber(left.getType()) && isNumber(right.getType())) {
        const ParsedExpressionType type = getStrongerType(left.getType(), right.getType());
        return this->createBinary(operatorToken,
            this->createCast(left, type), this->createCast(right, type));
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
        case ParsedExpressionType::Size: {
            return this->createBinaryOfType<size_t>(operatorToken,
                left.getSizeExpression(), right.getSizeExpression());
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
            throw this->createError("'" + operatorToken.getTokenValue() +
                "' does not work with streams, arrays and structures", operatorToken);
        }
    }
}

ParsedExpression Parser::createOutput(const Token& operatorToken,
    const ParsedExpression& stream) {
    if (!isOutputStream(stream.getType())) {
        throw this->createError("'<<' needs an output stream on its left side", operatorToken);
    }
    const Token& valueToken = this->peek();
    const ParsedExpression expression = this->parseAddition();
    switch (expression.getType()) {
        case ParsedExpressionType::Int: {
            return this->createOutputOfType<int>(stream, expression.getIntExpression());
        }
        case ParsedExpressionType::Size: {
            return this->createOutputOfType<size_t>(stream, expression.getSizeExpression());
        }
        case ParsedExpressionType::Float: {
            return this->createOutputOfType<float>(stream, expression.getFloatExpression());
        }
        case ParsedExpressionType::Char: {
            return this->createOutputOfType<char>(stream, expression.getCharExpression());
        }
        case ParsedExpressionType::Bool: {
            return this->createOutputOfType<bool>(stream, expression.getBoolExpression());
        }
        case ParsedExpressionType::CharArray: {
            return this->createOutputOfType<SemanticArrayBase*>(
                stream, expression.getArrayExpression());
        }
        default: {
            if (isArray(expression.getType())) {
                throw this->createError("Only an array of char_t can be printed", valueToken);
            }
            if (isStruct(expression.getType())) {
                throw this->createError("Only one field of a structure can be printed at a time",
                    valueToken);
            }
            throw this->createError("A stream cannot be printed", valueToken);
        }
    }
}

ParsedExpression Parser::createInput(const Token& operatorToken,
    const ParsedExpression& stream) {
    if (!isInputStream(stream.getType())) {
        throw this->createError("'>>' needs an input stream on its left side", operatorToken);
    }
    // only a variable can keep the read value
    const Token& nameToken = this->expect(TokenType::Identifier, "a name");
    // a copy because a hidden variable can be declared after it
    const SemanticSymbol symbol = this->findSymbol(nameToken);
    if (symbol.getIsConstant()) {
        throw this->createError("Cannot change the constant '" +
            symbol.getName() + "'", nameToken);
    }
    const bool isElement = this->peek().getTokenType() == TokenType::LeftBracket;
    if (this->peek().getTokenType() == TokenType::Dot ||
        (isStruct(symbol.getType()) && !isElement) ||
        (symbol.getType() == ParsedExpressionType::StructArray && isElement)) {
        const ParsedPlace place = this->parseSymbolPlace(symbol, true);
        if (isStruct(place.type)) {
            throw this->createError("Only one field of the structure '" +
                place.name + "' can be read at a time", nameToken);
        }
        if (isArray(place.type)) {
            throw this->createError("Only one element of the array '" +
                place.name + "' can be read at a time", nameToken);
        }
        return this->createInputPlace(stream, place);
    }
    if (isElement) {
        return this->createInputElement(stream, symbol);
    }
    switch (symbol.getType()) {
        case ParsedExpressionType::Int: {
            return this->createInputOfType<int>(stream,
                this->createVariableOfType<int>(symbol));
        }
        case ParsedExpressionType::Size: {
            return this->createInputOfType<size_t>(stream,
                this->createVariableOfType<size_t>(symbol));
        }
        case ParsedExpressionType::Float: {
            return this->createInputOfType<float>(stream,
                this->createVariableOfType<float>(symbol));
        }
        case ParsedExpressionType::Char: {
            return this->createInputOfType<char>(stream,
                this->createVariableOfType<char>(symbol));
        }
        case ParsedExpressionType::Bool: {
            return this->createInputOfType<bool>(stream,
                this->createVariableOfType<bool>(symbol));
        }
        default: {
            if (isArray(symbol.getType())) {
                throw this->createError("Only one element of the array '" +
                    symbol.getName() + "' can be read at a time", nameToken);
            }
            throw this->createError("A stream cannot be read", nameToken);
        }
    }
}

ParsedExpression Parser::createInputElement(const ParsedExpression& stream,
    const SemanticSymbol& symbol) {
    ExpressionBase<size_t>* index = this->parseArrayIndex(symbol.getName(), symbol.getType());
    switch (symbol.getType()) {
        case ParsedExpressionType::IntArray: {
            return this->createInputOfType<int>(stream,
                this->createElementOfType<int>(symbol, index));
        }
        case ParsedExpressionType::SizeArray: {
            return this->createInputOfType<size_t>(stream,
                this->createElementOfType<size_t>(symbol, index));
        }
        case ParsedExpressionType::FloatArray: {
            return this->createInputOfType<float>(stream,
                this->createElementOfType<float>(symbol, index));
        }
        case ParsedExpressionType::CharArray: {
            return this->createInputOfType<char>(stream,
                this->createElementOfType<char>(symbol, index));
        }
        default: {
            return this->createInputOfType<bool>(stream,
                this->createElementOfType<bool>(symbol, index));
        }
    }
}

ParsedExpression Parser::createInputPlace(const ParsedExpression& stream,
    const ParsedPlace& place) {
    switch (place.type) {
        case ParsedExpressionType::Int: {
            return this->createInputOfType<int>(stream,
                this->createFieldOfType<int>(place));
        }
        case ParsedExpressionType::Size: {
            return this->createInputOfType<size_t>(stream,
                this->createFieldOfType<size_t>(place));
        }
        case ParsedExpressionType::Float: {
            return this->createInputOfType<float>(stream,
                this->createFieldOfType<float>(place));
        }
        case ParsedExpressionType::Char: {
            return this->createInputOfType<char>(stream,
                this->createFieldOfType<char>(place));
        }
        default: {
            return this->createInputOfType<bool>(stream,
                this->createFieldOfType<bool>(place));
        }
    }
}

template <class T>
ParsedExpression Parser::createOutputOfType(const ParsedExpression& stream,
    ExpressionBase<T>* expression) {
    return this->addStream(new StreamExpressionOutput<T>(
        stream.getStreamExpression(), expression), stream.getType());
}

template <class T>
ParsedExpression Parser::createInputOfType(const ParsedExpression& stream,
    VariableBase<T>* variable) {
    return this->addStream(new StreamExpressionInput<T>(
        stream.getStreamExpression(), variable), stream.getType());
}

ParsedExpression Parser::createConsoleStream(const ParsedExpressionType type) {
    if (type == ParsedExpressionType::Istream) {
        return this->addStream(new StreamIs(std::cin), type);
    }
    return this->addStream(new StreamOs(std::cout), type);
}

ParsedExpression Parser::addStream(ExpressionBase<const StreamBase*>* stream,
    const ParsedExpressionType type) {
    this->program.addExpression(stream);
    return ParsedExpression(stream, type);
}

ParsedExpression Parser::createLogical(const TokenType operatorType,
    const ParsedExpression& left, const ParsedExpression& right) {
    ExpressionBase<bool>* leftBool = left.getBoolExpression();
    ExpressionBase<bool>* rightBool = right.getBoolExpression();
    if (operatorType == TokenType::And) {
        return this->addExpression<bool>(new BinaryExpressionAnd(leftBool, rightBool));
    }
    return this->addExpression<bool>(new BinaryExpressionOr(leftBool, rightBool));
}

ParsedExpression Parser::createNegation(const Token& operatorToken,
    const ParsedExpression& operand) {
    switch (operand.getType()) {
        case ParsedExpressionType::Char: {
            return this->createNegation(operatorToken,
                this->createCast(operand, ParsedExpressionType::Int));
        }
        case ParsedExpressionType::Int: {
            return this->addExpression<int>(
                new UnaryExpressionNegation<int>(operand.getIntExpression()));
        }
        case ParsedExpressionType::Size: {
            // 2147483648 is too big for int_t but -2147483648 is not
            const ConstantSize* number =
                dynamic_cast<ConstantSize*>(operand.getSizeExpression());
            SemanticCallStack emptyStack;
            if (number && number->evaluate(emptyStack) ==
                size_t(std::numeric_limits<int>::max()) + 1) {
                return this->addExpression<int>(
                    new ConstantInt(std::numeric_limits<int>::min()));
            }
            throw this->createError("'-' does not work with size_t", operatorToken);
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

ParsedExpression Parser::createCast(const ParsedExpression& operand,
    const ParsedExpressionType newType) {
    if (operand.getType() == newType) {
        return operand;
    }

    switch (operand.getType()) {
        case ParsedExpressionType::Int: {
            return this->createCastOfType<int>(operand.getIntExpression(), newType);
        }
        case ParsedExpressionType::Size: {
            return this->createCastOfType<size_t>(operand.getSizeExpression(), newType);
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
        case ParsedExpressionType::Size: {
            return this->addExpression<size_t>(new UnaryExpressionCast<T, size_t>(operand));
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

    if (operatorToken.getTokenType() == TokenType::Percent) {
        if constexpr (std::is_same<T, int>::value || std::is_same<T, size_t>::value) {
            return this->addExpression<T>(new BinaryExpressionModulo<T>(left, right));
        }
        throw this->createError("'" + operatorToken.getTokenValue() +
            "' works only with int_t and size_t", operatorToken);
    }
    if constexpr (std::is_same<T, int>::value || std::is_same<T, size_t>::value ||
        std::is_same<T, float>::value) {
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
