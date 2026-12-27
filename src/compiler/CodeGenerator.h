#pragma once

#include <map>
#include <string>
#include <vector>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "src/compiler/ValueType.hpp"
#include "src/expression/binary_expression/BinaryExpressionType.h"


// writes assembly for arm64
// x0 holds the result of the last expression, w0 is its first half
// a float number is there with its bits and goes to s0 only when it is needed
// x28 holds the count of the called functions
// x29 is the start of the variables of the current function
class CodeGenerator {
private:
    std::ostream& os;
    // the code of the current function, written after its
    // end because the count of its variables is needed first
    std::string code = "";
    size_t variablesCount = 0;
    size_t labelsCount = 0;
    // more than zero while the arguments of a call are compiled
    size_t openCalls = 0;
    std::string returnLabel = "";

    // the position of the current statement
    size_t row = 0;
    size_t column = 0;

    std::vector<std::string> breakLabels;
    std::vector<std::string> continueLabels;
    // the label of every function by its address
    std::map<const void*, std::string> functionLabels;
    // the labels of the messages of all errors
    std::map<std::string, std::string> messageLabels;
    // the code of the errors in the current function
    // by the message and the position
    std::map<std::string, std::string> errorLabels;
    std::string errorsCode = "";

    void write(const std::string& instruction);
    // any number can be placed in a register, 16 bits at a time
    void writeNumber(const std::string& registerName, const size_t number);
    // ldr or str for x0 and a variable
    void writeVariable(const std::string& instruction, const size_t index);
    // the place where the error is thrown
    std::string getErrorLabel(const std::string& message);
    // an error if x0 does not fit in int_t
    void checkInt();

    void castToInt(const ValueType oldType);
    void castToSize(const ValueType oldType);
    void castToFloat(const ValueType oldType);
    void castToChar(const ValueType oldType);
    void castToBool(const ValueType oldType);
    // the number becomes 64 bits long and must be checked after that
    void castFromFloat(const std::string& error);

    void compare(const ValueType type);
    void calculateInt(const BinaryExpressionType operation);
    void calculateSize(const BinaryExpressionType operation);
    void calculateFloat(const BinaryExpressionType operation);

    const std::string& getFunctionLabel(const void* function);

public:
    CodeGenerator(std::ostream& os);

    void setPosition(const size_t row, const size_t column);
    size_t getRow() const;
    size_t getColumn() const;
    // an error while compiling at the current position
    std::runtime_error createError(const std::string& message) const;

    std::string createLabel();
    void placeLabel(const std::string& label);
    void jump(const std::string& label);
    void jumpIfTrue(const std::string& label);
    void jumpIfFalse(const std::string& label);
    // comparing with x0 without changing it
    void jumpIfEqual(const ValueType type, const size_t number, const std::string& label);

    // keeping x0 while another expression is calculated
    void push();
    // the kept value goes to x1
    void pop();
    // the kept value goes back to x0
    void popResult();

    // all of them work with x0
    void loadNumber(const ValueType type, const size_t number);
    void loadVariable(const size_t index);
    void storeVariable(const size_t index);
    // a new variable or an argument of a call
    void declareVariable(const size_t index);
    void cast(const ValueType oldType, const ValueType newType);
    void negate(const ValueType type);
    void invert();
    // the left side is in x1 and the right one in x0
    void calculate(const BinaryExpressionType operation, const ValueType type);

    void loadConsoleOutput();
    // the stream is in x1 and the value in x0
    void print(const ValueType type);

    void enterLoop(const std::string& continueLabel, const std::string& breakLabel);
    void leaveLoop();
    // a continue in a switch is for the outer loop
    void enterSwitch(const std::string& breakLabel);
    void leaveSwitch();
    void jumpToBreak();
    void jumpToContinue();
    void jumpToReturn();

    // the function is recognized only by its address
    void enterFunction(const void* function, const size_t parametersCount);
    void leaveFunction(const bool isVoid);
    void enterCall();
    void leaveCall(const void* function, const size_t argumentsCount);
    // the start of the program and the messages
    void finish(const void* mainFunction);
};
