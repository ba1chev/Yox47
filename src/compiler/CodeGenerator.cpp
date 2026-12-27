#include <limits>

#include "src/compiler/CodeGenerator.h"
#include "src/statement/StatementError.h"


// the same limit as in the call stack of the interpreter
static const size_t MAX_FRAMES_COUNT = 1000;
// the biggest offset which fits in one instruction
static const size_t MAX_SHORT_OFFSET = 256;

static const std::string ZERO_ERROR = "Cannot divide by zero";
static const std::string INT_ERROR = "Too big or too small number for int_t";
static const std::string SIZE_ERROR = "Too big or too small number for size_t";
static const std::string CHAR_ERROR = "Too big or too small number for char_t";


// the condition of cset after a comparison
// empty if the operation is not a comparison
static std::string getCondition(const BinaryExpressionType operation, const ValueType type) {
    // size_t has no negative numbers so its conditions are different
    const bool isSize = type == ValueType::Size;
    const bool isFloat = type == ValueType::Float;
    switch (operation) {
        case BinaryExpressionType::Less: {
            if (isSize) {
                return "lo";
            }
            if (isFloat) {
                return "mi";
            }
            return "lt";
        }
        case BinaryExpressionType::LessEqual: {
            if (isSize || isFloat) {
                return "ls";
            }
            return "le";
        }
        case BinaryExpressionType::Greater: {
            if (isSize) {
                return "hi";
            }
            return "gt";
        }
        case BinaryExpressionType::GreaterEqual: {
            if (isSize) {
                return "hs";
            }
            return "ge";
        }
        case BinaryExpressionType::Equal: {
            return "eq";
        }
        case BinaryExpressionType::NotEqual: {
            return "ne";
        }
        default: {
            return "";
        }
    }
}


CodeGenerator::CodeGenerator(std::ostream& os): os(os) {
    this->os << ".section __TEXT,__text\n.p2align 2\n";
}

void CodeGenerator::write(const std::string& instruction) {
    this->code += "    " + instruction + "\n";
}

void CodeGenerator::writeNumber(const std::string& registerName, const size_t number) {
    this->write("mov " + registerName + ", #" + std::to_string(number & 0xFFFF));
    for (size_t shift = 16; shift < 64; shift += 16) {
        const size_t part = (number >> shift) & 0xFFFF;
        if (part != 0) {
            this->write("movk " + registerName + ", #" + std::to_string(part) +
                ", lsl #" + std::to_string(shift));
        }
    }
}

void CodeGenerator::writeVariable(const std::string& instruction, const size_t index) {
    if (index >= this->variablesCount) {
        this->variablesCount = index + 1;
    }
    const size_t offset = (index + 1) * 8;
    if (offset <= MAX_SHORT_OFFSET) {
        this->write(instruction + " x0, [x29, #-" + std::to_string(offset) + "]");
        return;
    }
    this->writeNumber("x9", offset);
    this->write("sub x9, x29, x9");
    this->write(instruction + " x0, [x9]");
}

void CodeGenerator::setPosition(const size_t row, const size_t column) {
    this->row = row;
    this->column = column;
}

size_t CodeGenerator::getRow() const {
    return this->row;
}

size_t CodeGenerator::getColumn() const {
    return this->column;
}

std::runtime_error CodeGenerator::createError(const std::string& message) const {
    return StatementError(message, this->row, this->column);
}

std::string CodeGenerator::getErrorLabel(const std::string& message) {
    const std::string key = StatementError(message, this->row, this->column).what();
    if (this->errorLabels.count(key) != 0) {
        return this->errorLabels[key];
    }
    if (this->messageLabels.count(message) == 0) {
        this->messageLabels[message] = this->createLabel();
    }

    const std::string label = this->createLabel();
    const std::string& messageLabel = this->messageLabels[message];
    this->errorLabels[key] = label;
    // written after the function so the normal code does not jump over it
    this->code.swap(this->errorsCode);
    this->placeLabel(label);
    this->write("adrp x0, " + messageLabel + "@PAGE");
    this->write("add x0, x0, " + messageLabel + "@PAGEOFF");
    this->writeNumber("x1", this->row);
    this->writeNumber("x2", this->column);
    this->write("bl _yox47_error");
    this->code.swap(this->errorsCode);
    return label;
}

std::string CodeGenerator::createLabel() {
    this->labelsCount += 1;
    return "L" + std::to_string(this->labelsCount);
}

void CodeGenerator::placeLabel(const std::string& label) {
    this->code += label + ":\n";
}

void CodeGenerator::jump(const std::string& label) {
    this->write("b " + label);
}

void CodeGenerator::jumpIfTrue(const std::string& label) {
    this->write("cbnz w0, " + label);
}

void CodeGenerator::jumpIfFalse(const std::string& label) {
    this->write("cbz w0, " + label);
}

void CodeGenerator::jumpIfEqual(const ValueType type, const size_t number,
    const std::string& label) {
    // the value stays in x0 for the next case
    switch (type) {
        case ValueType::Size: {
            this->writeNumber("x1", number);
            this->write("cmp x0, x1");
            break;
        }
        case ValueType::Float: {
            this->writeNumber("x1", number);
            this->write("fmov s0, w0");
            this->write("fmov s1, w1");
            this->write("fcmp s0, s1");
            break;
        }
        default: {
            this->writeNumber("x1", number & 0xFFFFFFFF);
            this->write("cmp w0, w1");
            break;
        }
    }
    this->write("b.eq " + label);
}

void CodeGenerator::push() {
    // the stack must always be aligned to 16 bytes
    this->write("str x0, [sp, #-16]!");
}

void CodeGenerator::pop() {
    this->write("ldr x1, [sp], #16");
}

void CodeGenerator::popResult() {
    this->write("ldr x0, [sp], #16");
}

void CodeGenerator::loadNumber(const ValueType type, const size_t number) {
    switch (type) {
        case ValueType::Int:
        case ValueType::Char:
        case ValueType::Bool: {
            // only the part for int is needed
            this->writeNumber("x0", number & 0xFFFFFFFF);
            break;
        }
        case ValueType::Size:
        case ValueType::Float: {
            this->writeNumber("x0", number);
            break;
        }
        default: {
            throw this->createError("A text cannot be compiled yet");
        }
    }
}

void CodeGenerator::loadVariable(const size_t index) {
    this->writeVariable("ldr", index);
}

void CodeGenerator::storeVariable(const size_t index) {
    this->writeVariable("str", index);
}

void CodeGenerator::declareVariable(const size_t index) {
    if (this->openCalls > 0) {
        // the called function takes its arguments from the stack
        this->push();
        return;
    }
    this->storeVariable(index);
}

void CodeGenerator::cast(const ValueType oldType, const ValueType newType) {
    if (oldType == newType) {
        return;
    }
    switch (newType) {
        case ValueType::Int: {
            this->castToInt(oldType);
            break;
        }
        case ValueType::Size: {
            this->castToSize(oldType);
            break;
        }
        case ValueType::Float: {
            this->castToFloat(oldType);
            break;
        }
        case ValueType::Char: {
            this->castToChar(oldType);
            break;
        }
        case ValueType::Bool: {
            this->castToBool(oldType);
            break;
        }
        default: {
            throw this->createError("The value cannot be converted");
        }
    }
}

void CodeGenerator::castToInt(const ValueType oldType) {
    switch (oldType) {
        case ValueType::Size: {
            this->writeNumber("x1", std::numeric_limits<int>::max());
            this->write("cmp x0, x1");
            this->write("b.hi " + this->getErrorLabel(INT_ERROR));
            break;
        }
        case ValueType::Float: {
            this->castFromFloat(INT_ERROR);
            this->checkInt();
            break;
        }
        default: {
            // char and bool are already kept as int
            break;
        }
    }
}

void CodeGenerator::castToChar(const ValueType oldType) {
    switch (oldType) {
        case ValueType::Int: {
            this->write("cmp w0, w0, sxtb");
            this->write("b.ne " + this->getErrorLabel(CHAR_ERROR));
            break;
        }
        case ValueType::Size: {
            this->write("cmp x0, #" +
                std::to_string(std::numeric_limits<char>::max()));
            this->write("b.hi " + this->getErrorLabel(CHAR_ERROR));
            break;
        }
        case ValueType::Float: {
            this->castFromFloat(CHAR_ERROR);
            this->write("cmp x0, w0, sxtb");
            this->write("b.ne " + this->getErrorLabel(CHAR_ERROR));
            break;
        }
        default: {
            // true is already 1 and false is 0
            break;
        }
    }
}

void CodeGenerator::castToSize(const ValueType oldType) {
    if (oldType != ValueType::Float) {
        // a negative number starts again from the biggest one as in C++
        this->write("sxtw x0, w0");
        return;
    }
    // more than -1 because the part after the point is removed
    this->write("fmov s0, w0");
    this->write("fmov s1, #-1.0");
    this->write("fcmp s0, s1");
    this->write("b.le " + this->getErrorLabel(SIZE_ERROR));
    // less than 2 to the power of 64
    this->writeNumber("x1", getNumberBits<float>(18446744073709551616.0f));
    this->write("fmov s1, w1");
    this->write("fcmp s0, s1");
    this->write("b.ge " + this->getErrorLabel(SIZE_ERROR));
    this->write("fcvtzu x0, s0");
}

void CodeGenerator::castToFloat(const ValueType oldType) {
    if (oldType == ValueType::Size) {
        this->write("ucvtf s0, x0");
    } else {
        this->write("scvtf s0, w0");
    }
    this->write("fmov w0, s0");
}

void CodeGenerator::castToBool(const ValueType oldType) {
    switch (oldType) {
        case ValueType::Size: {
            this->write("cmp x0, #0");
            break;
        }
        case ValueType::Float: {
            this->write("fmov s0, w0");
            this->write("fcmp s0, #0.0");
            break;
        }
        default: {
            this->write("cmp w0, #0");
            break;
        }
    }
    this->write("cset w0, ne");
}

void CodeGenerator::castFromFloat(const std::string& error) {
    // the result of infinity - infinity is not equal even to itself
    this->write("fmov s0, w0");
    this->write("fcmp s0, s0");
    this->write("b.vs " + this->getErrorLabel(error));
    // a number which does not fit becomes the biggest
    // or the smallest one for 64 bits
    this->write("fcvtzs x0, s0");
}

void CodeGenerator::checkInt() {
    // x0 holds the whole result and w0 only the part for int
    this->write("cmp x0, w0, sxtw");
    this->write("b.ne " + this->getErrorLabel(INT_ERROR));
}

void CodeGenerator::negate(const ValueType type) {
    if (type == ValueType::Float) {
        this->write("fmov s0, w0");
        this->write("fneg s0, s0");
        this->write("fmov w0, s0");
        return;
    }
    this->write("sxtw x0, w0");
    this->write("neg x0, x0");
    this->checkInt();
}

void CodeGenerator::invert() {
    this->write("cmp w0, #0");
    this->write("cset w0, eq");
}

void CodeGenerator::calculate(const BinaryExpressionType operation, const ValueType type) {
    const std::string condition = getCondition(operation, type);
    if (condition != "") {
        this->compare(type);
        this->write("cset w0, " + condition);
        return;
    }
    switch (type) {
        case ValueType::Int: {
            this->calculateInt(operation);
            break;
        }
        case ValueType::Size: {
            this->calculateSize(operation);
            break;
        }
        case ValueType::Float: {
            this->calculateFloat(operation);
            break;
        }
        default: {
            throw this->createError("The operator cannot be compiled");
        }
    }
}

void CodeGenerator::compare(const ValueType type) {
    switch (type) {
        case ValueType::Size: {
            this->write("cmp x1, x0");
            break;
        }
        case ValueType::Float: {
            this->write("fmov s1, w1");
            this->write("fmov s0, w0");
            this->write("fcmp s1, s0");
            break;
        }
        default: {
            this->write("cmp w1, w0");
            break;
        }
    }
}

void CodeGenerator::calculateInt(const BinaryExpressionType operation) {
    switch (operation) {
        case BinaryExpressionType::Addition: {
            this->write("sxtw x1, w1");
            this->write("add x0, x1, w0, sxtw");
            this->checkInt();
            break;
        }
        case BinaryExpressionType::Subtraction: {
            this->write("sxtw x1, w1");
            this->write("sub x0, x1, w0, sxtw");
            this->checkInt();
            break;
        }
        case BinaryExpressionType::Multiplication: {
            this->write("smull x0, w1, w0");
            this->checkInt();
            break;
        }
        case BinaryExpressionType::Division: {
            this->write("cbz w0, " + this->getErrorLabel(ZERO_ERROR));
            this->write("sxtw x1, w1");
            this->write("sxtw x0, w0");
            this->write("sdiv x0, x1, x0");
            this->checkInt();
            break;
        }
        case BinaryExpressionType::Modulo: {
            this->write("cbz w0, " + this->getErrorLabel(ZERO_ERROR));
            this->write("sdiv w2, w1, w0");
            this->write("msub w0, w2, w0, w1");
            break;
        }
        default: {
            throw this->createError("The operator cannot be compiled");
        }
    }
}

void CodeGenerator::calculateSize(const BinaryExpressionType operation) {
    // the result starts again from zero when it is too big
    switch (operation) {
        case BinaryExpressionType::Addition: {
            this->write("add x0, x1, x0");
            break;
        }
        case BinaryExpressionType::Subtraction: {
            this->write("sub x0, x1, x0");
            break;
        }
        case BinaryExpressionType::Multiplication: {
            this->write("mul x0, x1, x0");
            break;
        }
        case BinaryExpressionType::Division: {
            this->write("cbz x0, " + this->getErrorLabel(ZERO_ERROR));
            this->write("udiv x0, x1, x0");
            break;
        }
        case BinaryExpressionType::Modulo: {
            this->write("cbz x0, " + this->getErrorLabel(ZERO_ERROR));
            this->write("udiv x2, x1, x0");
            this->write("msub x0, x2, x0, x1");
            break;
        }
        default: {
            throw this->createError("The operator cannot be compiled");
        }
    }
}

void CodeGenerator::calculateFloat(const BinaryExpressionType operation) {
    // the float numbers have their own registers
    this->write("fmov s1, w1");
    this->write("fmov s0, w0");
    switch (operation) {
        case BinaryExpressionType::Addition: {
            this->write("fadd s0, s1, s0");
            break;
        }
        case BinaryExpressionType::Subtraction: {
            this->write("fsub s0, s1, s0");
            break;
        }
        case BinaryExpressionType::Multiplication: {
            this->write("fmul s0, s1, s0");
            break;
        }
        case BinaryExpressionType::Division: {
            this->write("fcmp s0, #0.0");
            this->write("b.eq " + this->getErrorLabel(ZERO_ERROR));
            this->write("fdiv s0, s1, s0");
            break;
        }
        default: {
            throw this->createError("The operator cannot be compiled");
        }
    }
    this->write("fmov w0, s0");
}

void CodeGenerator::loadConsoleOutput() {
    this->write("bl _yox47_cout");
}

void CodeGenerator::print(const ValueType type) {
    // the function takes the stream first and then the value
    this->write("mov x2, x0");
    this->write("mov x0, x1");
    this->write("mov x1, x2");
    switch (type) {
        case ValueType::Int: {
            this->write("bl _yox47_print_int");
            break;
        }
        case ValueType::Char: {
            this->write("bl _yox47_print_char");
            break;
        }
        case ValueType::Bool: {
            this->write("bl _yox47_print_bool");
            break;
        }
        case ValueType::Size: {
            this->write("bl _yox47_print_size");
            break;
        }
        case ValueType::Float: {
            this->write("fmov s0, w1");
            this->write("bl _yox47_print_float");
            break;
        }
        default: {
            throw this->createError("An array cannot be printed when compiled yet");
        }
    }
}

void CodeGenerator::enterLoop(const std::string& continueLabel, const std::string& breakLabel) {
    this->continueLabels.push_back(continueLabel);
    this->breakLabels.push_back(breakLabel);
}

void CodeGenerator::leaveLoop() {
    this->continueLabels.pop_back();
    this->breakLabels.pop_back();
}

void CodeGenerator::enterSwitch(const std::string& breakLabel) {
    this->breakLabels.push_back(breakLabel);
}

void CodeGenerator::leaveSwitch() {
    this->breakLabels.pop_back();
}

void CodeGenerator::jumpToBreak() {
    this->jump(this->breakLabels.back());
}

void CodeGenerator::jumpToContinue() {
    this->jump(this->continueLabels.back());
}

void CodeGenerator::jumpToReturn() {
    this->jump(this->returnLabel);
}

const std::string& CodeGenerator::getFunctionLabel(const void* function) {
    if (this->functionLabels.count(function) == 0) {
        this->functionLabels[function] =
            "function_" + std::to_string(this->functionLabels.size() + 1);
    }
    return this->functionLabels[function];
}

void CodeGenerator::enterFunction(const void* function, const size_t parametersCount) {
    this->os << "\n" << this->getFunctionLabel(function) << ":\n";
    this->variablesCount = 0;
    this->returnLabel = this->createLabel();
    // the arguments become the first variables
    for (size_t i = 0; i < parametersCount; i++) {
        const size_t offset = 16 * (parametersCount - i);
        this->write("ldr x0, [x29, #" + std::to_string(offset) + "]");
        this->storeVariable(i);
    }
}

void CodeGenerator::leaveFunction(const bool isVoid) {
    if (!isVoid) {
        this->jump(this->getErrorLabel("The function has ended without a return"));
    }
    this->placeLabel(this->returnLabel);
    this->write("mov sp, x29");
    this->write("ldp x29, x30, [sp], #16");
    this->write("ret");

    const std::string functionCode = this->code;
    this->code = "";
    // making a place for the variables, aligned to 16 bytes
    this->write("stp x29, x30, [sp, #-16]!");
    this->write("mov x29, sp");
    this->writeNumber("x9", (this->variablesCount + 1) / 2 * 16);
    this->write("sub sp, sp, x9");
    this->os << this->code << functionCode << this->errorsCode;
    this->code = "";
    this->errorsCode = "";
    this->errorLabels.clear();
}

void CodeGenerator::enterCall() {
    this->openCalls += 1;
}

void CodeGenerator::leaveCall(const void* function, const size_t argumentsCount) {
    this->openCalls -= 1;
    this->write("cmp x28, #" + std::to_string(MAX_FRAMES_COUNT));
    this->write("b.hs " + this->getErrorLabel("Stack overflow"));
    this->write("add x28, x28, #1");
    this->write("bl " + this->getFunctionLabel(function));
    this->write("sub x28, x28, #1");
    if (argumentsCount > 0) {
        // the arguments are not needed any more
        this->writeNumber("x9", argumentsCount * 16);
        this->write("add sp, sp, x9");
    }
}

void CodeGenerator::finish(const void* mainFunction) {
    this->os << "\n.globl _main\n_main:\n";
    this->write("stp x29, x30, [sp, #-16]!");
    this->write("str x28, [sp, #-16]!");
    this->write("mov x28, #1");
    this->write("bl " + this->getFunctionLabel(mainFunction));
    this->write("ldr x28, [sp], #16");
    this->write("ldp x29, x30, [sp], #16");
    this->write("ret");
    this->os << this->code;
    this->code = "";

    this->os << "\n.section __TEXT,__cstring\n";
    for (const std::pair<const std::string, std::string>& message : this->messageLabels) {
        this->os << message.second << ":\n    .asciz \"" << message.first << "\"\n";
    }
}
