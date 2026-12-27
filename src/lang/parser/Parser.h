#pragma once

#include <list>
#include <string>
#include <vector>
#include <cstddef>
#include <stdexcept>

#include "src/lang/program/Program.h"
#include "src/lang/lexer/token/Token.h"
#include "src/lang/semantic/SemanticScope.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/parser/parsed_struct/ParsedPlace.h"
#include "src/lang/parser/parsed_struct/ParsedField.h"
#include "src/lang/parser/parsed_struct/ParsedStruct.h"
#include "src/lang/expression/variable/VariableBase.hpp"
#include "src/lang/parser/parsed_function/ParsedFunction.h"
#include "src/lang/expression/function_call/FunctionCall.hpp"
#include "src/lang/semantic/semantic_struct/SemanticStruct.hpp"
#include "src/lang/parser/parsed_expression/ParsedExpression.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"
#include "src/lang/statement/function_declaration/parameter/ParameterBase.h"
#include "src/lang/expression/variable/variable_struct_field/VariableStructField.hpp"
#include "src/lang/expression/variable/variable_array_element/VariableArrayElement.hpp"


class Parser {
private:
    std::vector<Token> tokens;
    // the index of the next token
    size_t position = 0;
    Program program;
    SemanticScope scope;
    std::vector<ParsedFunction> functions;
    // a list because the symbols keep pointers to the structures
    std::list<ParsedStruct> structures;
    // copies of the structures, their fields have the values from {1, 2}
    std::list<ParsedStruct> structValues;
    // the places for the structures returned by the called functions
    // declared before the statement which needs them
    HeterogeneousVector<StatementBase> hiddenStatements;
    size_t hiddenCount = 0;
    // the function whose body is being read
    const ParsedFunction* currentFunction = nullptr;
    // how many loops and switches are open at the moment
    size_t openLoops = 0;
    size_t openSwitches = 0;

    const Token& peek() const;
    const Token& advance();
    // throwing an error if the next token is different
    const Token& expect(const TokenType tokenType, const std::string& expected);
    std::runtime_error createError(const std::string& message, const Token& token) const;

    bool isTypeNext() const;
    ParsedExpressionType parseType();
    // the type after arr_t
    ParsedExpressionType parseElementType();
    ParsedExpressionType parseReturnType();
    // the name after struct_t
    const ParsedStruct* parseStructName();
    // the structure is needed only if the new type is a structure
    void checkConversion(const ParsedExpression& expression,
        const ParsedExpressionType newType, const Token& token,
        const ParsedStruct* structure = nullptr) const;

    // a structure must be written above everything which uses it
    void parseStruct();
    void parseStructField(ParsedStruct& structure);
    void checkStructSize(const size_t size, const Token& token) const;

    // the headers are read first so a function
    // can call another one written below it
    void parseFunctionHeader();
    std::vector<SemanticSymbol> parseParameters();
    void skipFunctionBody();
    void parseFunctionBody(const ParsedFunction& function);

    // the caller owns the returned statement
    StatementBase* parseStatement();
    // choosing the statement by its first token
    StatementBase* parseStatementByToken();
    StatementBase* parseDeclaration();
    // a stream without a value uses the console
    ParsedExpression parseDeclarationValue(const ParsedExpressionType type);
    // open("...") or open(name), where name is an array of char_t
    StatementBase* parseOpen(const ParsedExpressionType type);
    StatementBase* parseArrayDeclaration(const Token& nameToken,
        const ParsedExpressionType type, const ParsedStruct* structure,
        const bool isConstant);
    StatementBase* parseStructDeclaration(const Token& nameToken,
        const ParsedStruct* structure, const bool isConstant);
    // zero means that the size is the count of the values
    size_t parseArraySize();
    // the values between { and } or the symbols of a text
    std::vector<ParsedExpression> parseArrayValues(const ParsedExpressionType elementType,
        const ParsedStruct* structure);
    // {1, 2}, the other fields take their first values
    ParsedExpression parseStructValues(const ParsedStruct& structure);
    // the value of a field or of a variable, it is already checked
    // only for a structure it can be {1, 2}
    ParsedExpression parseValue(const ParsedExpressionType type,
        const ParsedStruct* structure);
    // the size of an array when its values are known
    size_t getArraySize(const size_t parsedSize, const size_t valuesCount,
        const Token& nameToken) const;
    // an assignment ends with ; or with ) in the for loop
    StatementBase* parseAssignment(const TokenType endType, const std::string& end);
    StatementBase* parseArrayAssignment(const SemanticSymbol symbol,
        const TokenType endType, const std::string& end);
    // changing a structure or something in it
    StatementBase* parsePlaceAssignment(const SemanticSymbol& symbol,
        const TokenType endType, const std::string& end);
    StatementBase* parseStructCopy(const ParsedPlace& place, const Token& operatorToken);
    // += is Plus and so on, only = stays the same
    TokenType getBinaryType(const Token& operatorToken) const;
    // the value after = or 1 for ++ and --
    ParsedExpression parseAssignedValue(const Token& operatorToken);
    StatementBase* parseIf();
    StatementBase* parseWhile();
    StatementBase* parseFor();
    StatementBase* parseSwitch();
    StatementBase* parseBreak();
    StatementBase* parseContinue();
    StatementBase* parseReturn();
    StatementBase* parseCallStatement();
    // reading or printing on its own line
    StatementBase* parseStreamStatement();
    // the statements between { and }
    HeterogeneousVector<StatementBase> parseBody();
    // a body with its own visible names
    HeterogeneousVector<StatementBase> parseBlock();
    HeterogeneousVector<StatementBase> parseLoopBody();
    // any expression casted to bool
    ExpressionBase<bool>* parseCondition();
    // a reading from a stream becomes true if it is successful
    ParsedExpression convertToBool(const ParsedExpression& expression, const Token& token);

    ParsedExpression parseExpression();
    // every method handles one priority
    // and calls the next one which is stronger
    ParsedExpression parseOr();
    ParsedExpression parseAnd();
    ParsedExpression parseEquality();
    ParsedExpression parseComparison();
    ParsedExpression parseStream();
    ParsedExpression parseAddition();
    ParsedExpression parseMultiplication();
    ParsedExpression parseUnary();
    // the fields and the elements after a structure
    ParsedExpression parsePostfix();
    ParsedExpression parsePrimary();
    // going forward while the next token is . or [
    // an error if a constant field must be changed
    ParsedPlace parsePlace(const ParsedExpression& structure,
        const std::string& name, const bool isChanged);
    void parsePlaceField(ParsedPlace& place, const bool isChanged);
    void parsePlaceElement(ParsedPlace& place);
    // the first name must be a structure or an array of structures
    ParsedPlace parseSymbolPlace(const SemanticSymbol& symbol, const bool isChanged);
    // sizeof(type) or sizeof(variable), the variable is not used
    ParsedExpression parseSizeof();
    size_t parseSizeofType();
    size_t parseSizeofVariable();
    // a number which does not fit in int_t
    ParsedExpression createBigNumber(const Token& token);
    ParsedExpression parseCall(const Token& nameToken);
    // the expression between [ and ]
    ExpressionBase<size_t>* parseArrayIndex(const std::string& name,
        const ParsedExpressionType type);
    // every argument declares one parameter
    HeterogeneousVector<StatementBase> parseArguments(const ParsedFunction& function,
        const Token& nameToken);

    // forgetting the hidden statements and returning them
    HeterogeneousVector<StatementBase> takeHiddenStatements();
    // moving them before the statement which needs them
    void placeHiddenStatements(HeterogeneousVector<StatementBase>& statements);
    // the last argument of a function which returns a structure
    // is the place where the function copies its result
    StatementBase* createHiddenArgument(const ParsedFunction& function,
        const Token& nameToken);

    const SemanticSymbol& findSymbol(const Token& nameToken) const;
    // returning nullptr if there is no such function
    const ParsedFunction* findFunction(const std::string& name) const;
    const ParsedFunction& findFunction(const Token& nameToken) const;
    StatementBase* createFunction(const ParsedExpressionType returnType,
        const std::vector<SemanticSymbol>& parameters);
    ParameterBase* createParameter(const SemanticSymbol& symbol);
    ParsedExpression createVariable(const SemanticSymbol& symbol);
    ParsedExpression createElement(const SemanticSymbol& symbol,
        ExpressionBase<size_t>* index);
    StatementBase* createElementAssignment(const SemanticSymbol& symbol,
        ExpressionBase<size_t>* index, const ParsedExpression& expression);
    StatementBase* createAssignment(const SemanticSymbol& symbol,
        const ParsedExpression& expression, const bool isDeclaration);
    // array[index] when the elements are structures
    ParsedExpression createStructElement(const SemanticSymbol& symbol,
        ExpressionBase<size_t>* index);
    ParsedExpression createPlaceValue(const ParsedPlace& place);
    ExpressionBase<StructAddress>* createPlaceAddress(const ParsedPlace& place);
    // a hidden variable for a whole array from a structure
    ParsedExpression createArrayView(const ParsedPlace& place);
    StatementBase* createArrayViewStatement(const ParsedPlace& place);
    StatementBase* createPlaceAssignment(const ParsedPlace& place,
        const ParsedExpression& expression);
    // destination = source for whole structures
    ExpressionBase<StructAddress>* createStructCopy(ExpressionBase<StructAddress>* destination,
        const ParsedExpression& source);
    StatementBase* createStructCopyStatement(ExpressionBase<StructAddress>* destination,
        const ParsedExpression& source);
    // {1, 2} as an expression with a hidden structure
    ExpressionBase<StructAddress>* createStructValue(const ParsedExpression& values);
    // the statements which give all fields their first values
    // in an expression all hidden variables must be declared before it
    void addFieldValues(ExpressionBase<StructAddress>* address, const size_t offset,
        const ParsedStruct& structure, const bool isInExpression,
        HeterogeneousVector<StatementBase>& statements);
    // the value can be {1, 2} or another structure
    void addStructValue(const ParsedPlace& place, const ParsedExpression& value,
        const bool isInExpression, HeterogeneousVector<StatementBase>& statements);
    StatementBase* createStructInitialization(ExpressionBase<StructAddress>* firstStruct,
        const size_t count, const ParsedStruct& structure, const bool isInExpression);
    // the symbol is a copy because hidden variables are declared after it
    StatementBase* createStructArray(const SemanticSymbol symbol,
        const std::vector<ParsedExpression>& values);
    ParsedExpression createBinary(const Token& operatorToken,
        const ParsedExpression& left, const ParsedExpression& right);
    ParsedExpression createOutput(const Token& operatorToken,
        const ParsedExpression& stream);
    ParsedExpression createInput(const Token& operatorToken,
        const ParsedExpression& stream);
    ParsedExpression createInputElement(const ParsedExpression& stream,
        const SemanticSymbol& symbol);
    ParsedExpression createInputPlace(const ParsedExpression& stream,
        const ParsedPlace& place);
    // both sides must be bool
    ParsedExpression createLogical(const TokenType operatorType,
        const ParsedExpression& left, const ParsedExpression& right);
    ParsedExpression createNegation(const Token& operatorToken,
        const ParsedExpression& operand);
    ParsedExpression createCast(const ParsedExpression& operand,
        const ParsedExpressionType newType);

    template <class T>
    VariableBase<T>* createVariableOfType(const SemanticSymbol& symbol);
    // declaring a variable with this name and returning it
    template <class T>
    VariableBase<T>* declareHiddenVariable(const std::string& name,
        const ParsedExpressionType type);
    template <class T>
    VariableArrayElement<T>* createElementOfType(const SemanticSymbol& symbol,
        ExpressionBase<size_t>* index);
    template <class T>
    VariableStructField<T>* createFieldOfType(const ParsedPlace& place);
    template <class T>
    StatementBase* createArrayOfType(const size_t size,
        const std::vector<ParsedExpression>& values);
    template <class T>
    StatementBase* createFunctionOfType(const HeterogeneousVector<ParameterBase>& parameters);
    template <class T>
    FunctionCall<T>* createCallOfType(const ParsedFunction& function,
        const HeterogeneousVector<StatementBase>& arguments);
    template <class T>
    StatementBase* createReturnOfType(const SemanticSymbol& symbol,
        const ParsedExpression& expression);
    template <class T>
    StatementBase* parseSwitchOfType(ExpressionBase<T>* expressionToCompare);
    template <class T>
    T parseCaseValue();
    template <class T>
    StatementBase* createAssignmentOfType(VariableBase<T>* variable,
        const ParsedExpression& expression, const bool isDeclaration);
    template <class T>
    ParsedExpression createBinaryOfType(const Token& operatorToken,
        ExpressionBase<T>* left, ExpressionBase<T>* right);
    template <class T>
    ParsedExpression createCastOfType(ExpressionBase<T>* operand,
        const ParsedExpressionType newType);
    template <class T>
    ParsedExpression createOutputOfType(const ParsedExpression& stream,
        ExpressionBase<T>* expression);
    template <class T>
    ParsedExpression createInputOfType(const ParsedExpression& stream,
        VariableBase<T>* variable);
    // the stream of the console, for a declaration without a value
    ParsedExpression createConsoleStream(const ParsedExpressionType type);
    ParsedExpression addStream(ExpressionBase<const StreamBase*>* stream,
        const ParsedExpressionType type);
    // giving the expression to the program
    template <class T>
    ParsedExpression addExpression(ExpressionBase<T>* expression);

public:
    Parser(const std::vector<Token>& tokens);

    // can be called only once
    Program parse();
};
