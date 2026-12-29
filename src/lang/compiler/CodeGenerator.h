#pragma once

#include <map>
#include <string>
#include <vector>
#include <utility>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "src/lang/compiler/ValueType.hpp"
#include "src/lang/utils/source_position/SourcePosition.h"
#include "src/lang/expression/binary_expression/BinaryExpressionType.h"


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
    // the variables which are alive at the moment and how many
    // of them own something, an array or an opened file
    size_t openVariables = 0;
    size_t openOwners = 0;
    // both counts at the start of every open block
    std::vector<std::pair<size_t, size_t>> openBlocks;
    size_t labelsCount = 0;
    // more than zero while the arguments of a call are compiled
    size_t openCalls = 0;
    std::string returnLabel = "";
    // how many values are kept with push at the moment
    size_t pushedCount = 0;
    // where a failed reading goes and how many values are kept there
    // empty if the reading is not a condition
    std::vector<std::pair<std::string, size_t>> checkLabels;

    // the position of the current statement
    SourcePosition position;

    // every label with the count of the owners which stay alive after it
    std::vector<std::pair<std::string, size_t>> breakLabels;
    std::vector<std::pair<std::string, size_t>> continueLabels;
    // the label of every function by its address
    std::map<const void*, std::string> functionLabels;
    // the labels of the messages of all errors and the names of the files
    std::map<std::string, std::string> messageLabels;
    // the labels of the texts in quotes
    std::map<std::string, std::string> textLabels;
    // the code of the errors in the current function
    // by the message and the position
    std::map<std::string, std::string> errorLabels;
    std::string errorsCode = "";

    void write(const std::string& instruction);
    // any number can be placed in a register, 16 bits at a time
    void writeNumber(const std::string& registerName, const size_t number);
    void writeAddress(const std::string& registerName, const std::string& label);
    // calling a function which is written in C++
    void writeCall(const std::string& functionName);
    // ldr or str for a register and a variable
    void writeVariable(const std::string& instruction,
        const std::string& registerName, const size_t index);
    // moving a value between x0 or x1 and the memory
    void loadFrom(const ValueType type, const std::string& address);
    void storeTo(const ValueType type, const std::string& address);
    // the address of a field, the structure is in x0
    std::string getFieldAddress(const size_t offset);
    std::string getMessageLabel(const std::string& message);
    // the last three arguments of the functions which can fail
    void writePosition();
    // the place where the error is thrown
    std::string getErrorLabel(const std::string& message);
    // an error if the index in x0 is not less than the size in x3
    // and then x0 becomes the address of the element after x1
    void loadElementAddress(const size_t elementSize);
    // the size of the array must be in x3
    std::string getIndexErrorLabel();
    // deleting the last arrays and closing the last files, x0 is changed
    void deleteOwners(const size_t count);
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

    void setPosition(const SourcePosition& position);
    const SourcePosition& getPosition() const;
    // an error while compiling at the current position
    std::runtime_error createError(const std::string& message) const;

    std::string createLabel();
    void placeLabel(const std::string& label);
    void jump(const std::string& label);
    void jumpIfTrue(const std::string& label);
    void jumpIfFalse(const std::string& label);
    // comparing the addresses in x0 and x1
    void jumpIfDifferent(const std::string& label);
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
    void declareVariable();
    // the variables declared in a block die at its end
    void enterBlock();
    void leaveBlock();

    // declares a variable for the array and returns its index
    size_t createArray(const ValueType elementType, const size_t size);
    // the index of the element is in x0
    void loadElement(const ValueType elementType, const size_t arrayIndex);
    // the index of the element is in x0 and the value in x1
    void storeElement(const ValueType elementType, const size_t arrayIndex);
    // declares a variable for the structure, all bytes are zero
    void createStruct(const size_t size);
    void createStructArray(const size_t size, const size_t structSize);
    // the array is in x1 and the index in x0, the result is an address
    void loadStructElement(const size_t structSize);
    // the same for an array which starts from the address in x1
    void loadPartElement(const size_t arraySize, const size_t elementSize);
    // moving the address in x0
    void addOffset(const size_t offset);
    // declares a variable for an array without its own elements
    void createArrayView();
    // the elements are in x0, the result is an array
    void loadArrayView(const size_t index, const size_t arraySize);
    // the structure is in x0
    void loadField(const ValueType type, const size_t offset);
    // the structure is in x0 and the value in x1
    void storeField(const ValueType type, const size_t offset);
    // from the structure in x1 to the one in x0, which stays in x0
    void copyStruct(const size_t size);
    // all bytes of the structure in x0 become zero
    void clearStruct(const size_t size);
    // an array which is a part of the program and never changes
    void loadText(const std::string& text);

    void cast(const ValueType oldType, const ValueType newType);
    void negate(const ValueType type);
    void invert();
    // the left side is in x1 and the right one in x0
    void calculate(const BinaryExpressionType operation, const ValueType type);

    void loadConsoleInput();
    void loadConsoleOutput();
    // the name is an array in x0, the file is a new variable
    void openFile(const bool isInput);
    // the stream is in x0 and is kept with push, the value goes to x0
    void read(const ValueType type);
    // a failed reading between them jumps to the label
    void enterCheck(const std::string& failLabel);
    void leaveCheck();
    // the stream is in x1 and the value in x0
    void print(const ValueType type);

    void enterLoop(const std::string& continueLabel, const std::string& breakLabel);
    void leaveLoop();
    // a continue in a switch is for the outer loop
    void enterSwitch(const std::string& breakLabel);
    void leaveSwitch();
    void jumpToBreak();
    void jumpToContinue();
    // the result of the function is in x0
    void jumpToReturn();

    // the function is recognized only by its address
    void enterFunction(const void* function, const size_t parametersCount,
        const bool isVoid);
    void leaveFunction(const bool isVoid);
    void enterCall();
    void leaveCall(const void* function, const size_t argumentsCount);
    // the start of the program and the messages
    void finish(const void* mainFunction);
};
