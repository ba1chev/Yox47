#include "src/compiler/CodeGenerator.h"
#include "src/statement/StatementError.h"


// the same limit as in the call stack of the interpreter
static const size_t MAX_FRAMES_COUNT = 1000;
// the biggest offset which fits in one instruction
static const size_t MAX_SHORT_OFFSET = 256;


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
    if (type != ValueType::Int && type != ValueType::Bool && type != ValueType::Char) {
        throw this->createError("A switch with this type cannot be compiled yet");
    }
    this->writeNumber("x1", number & 0xFFFFFFFF);
    this->write("cmp w0, w1");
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
        case ValueType::Size: {
            throw this->createError("size_t cannot be compiled yet");
        }
        case ValueType::Float: {
            throw this->createError("float_t cannot be compiled yet");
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
    if (oldType == ValueType::Int && newType == ValueType::Bool) {
        this->write("cmp w0, #0");
        this->write("cset w0, ne");
        return;
    }
    if (oldType == ValueType::Bool && newType == ValueType::Int) {
        // true is already 1 and false is 0
        return;
    }
    throw this->createError("Only int_t and bool_t can be converted when compiled yet");
}

void CodeGenerator::checkInt() {
    // x0 holds the whole result and w0 only the part for int
    this->write("cmp x0, w0, sxtw");
    this->write("b.ne " + this->getErrorLabel("Too big or too small number for int_t"));
}

void CodeGenerator::negate(const ValueType type) {
    if (type != ValueType::Int) {
        throw this->createError("'-' can be compiled only for int_t yet");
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
    if (type != ValueType::Int && type != ValueType::Bool && type != ValueType::Char) {
        throw this->createError("size_t and float_t cannot be compiled yet");
    }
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
            this->write("cbz w0, " + this->getErrorLabel("Cannot divide by zero"));
            this->write("sxtw x1, w1");
            this->write("sxtw x0, w0");
            this->write("sdiv x0, x1, x0");
            this->checkInt();
            break;
        }
        case BinaryExpressionType::Modulo: {
            this->write("cbz w0, " + this->getErrorLabel("Cannot divide by zero"));
            this->write("sdiv w2, w1, w0");
            this->write("msub w0, w2, w0, w1");
            break;
        }
        case BinaryExpressionType::Less: {
            this->write("cmp w1, w0");
            this->write("cset w0, lt");
            break;
        }
        case BinaryExpressionType::LessEqual: {
            this->write("cmp w1, w0");
            this->write("cset w0, le");
            break;
        }
        case BinaryExpressionType::Greater: {
            this->write("cmp w1, w0");
            this->write("cset w0, gt");
            break;
        }
        case BinaryExpressionType::GreaterEqual: {
            this->write("cmp w1, w0");
            this->write("cset w0, ge");
            break;
        }
        case BinaryExpressionType::Equal: {
            this->write("cmp w1, w0");
            this->write("cset w0, eq");
            break;
        }
        case BinaryExpressionType::NotEqual: {
            this->write("cmp w1, w0");
            this->write("cset w0, ne");
            break;
        }
        default: {
            // && and || do not always need their right side
            throw this->createError("The operator cannot be compiled");
        }
    }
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
        default: {
            throw this->createError("This value cannot be printed when compiled yet");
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
