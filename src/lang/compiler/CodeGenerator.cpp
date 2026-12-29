#include <limits>

#include "src/lang/compiler/Platform.h"
#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementError.h"


// the same limit as in the call stack of the interpreter
static const size_t MAX_FRAMES_COUNT = 1000;
// the biggest offset which fits in one instruction
static const size_t MAX_SHORT_OFFSET = 256;
// the biggest offset from an address which every ldr and str can use
static const size_t MAX_FIELD_OFFSET = 4095;

static const std::string ZERO_ERROR = "Cannot divide by zero";
static const std::string INT_ERROR = "Too big or too small number for int_t";
static const std::string SIZE_ERROR = "Too big or too small number for size_t";
static const std::string CHAR_ERROR = "Too big or too small number for char_t";


// how many times 1 is shifted to become the size of one element
static size_t getElementShift(const ValueType elementType) {
    switch (elementType) {
        case ValueType::Size: {
            return 3;
        }
        case ValueType::Char:
        case ValueType::Bool: {
            return 0;
        }
        default: {
            return 2;
        }
    }
}

// the elements start from x2 and the index is in x0
static std::string getElementAddress(const ValueType elementType) {
    const size_t shift = getElementShift(elementType);
    if (shift == 0) {
        return "[x2, x0]";
    }
    return "[x2, x0, lsl #" + std::to_string(shift) + "]";
}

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
    this->os << getCodeSection() << "\n.p2align 2\n";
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

void CodeGenerator::writeAddress(const std::string& registerName, const std::string& label) {
    this->write("adrp " + registerName + ", " + getPageAddress(label));
    this->write("add " + registerName + ", " + registerName + ", " + getPageOffset(label));
}

void CodeGenerator::writeCall(const std::string& functionName) {
    this->write("bl " + getSymbolName(functionName));
}

void CodeGenerator::writeVariable(const std::string& instruction,
    const std::string& registerName, const size_t index) {
    if (index >= this->variablesCount) {
        this->variablesCount = index + 1;
    }
    const size_t offset = (index + 1) * 8;
    if (offset <= MAX_SHORT_OFFSET) {
        this->write(instruction + " " + registerName +
            ", [x29, #-" + std::to_string(offset) + "]");
        return;
    }
    this->writeNumber("x9", offset);
    this->write("sub x9, x29, x9");
    this->write(instruction + " " + registerName + ", [x9]");
}

void CodeGenerator::setPosition(const SourcePosition& position) {
    this->position = position;
}

const SourcePosition& CodeGenerator::getPosition() const {
    return this->position;
}

std::runtime_error CodeGenerator::createError(const std::string& message) const {
    return StatementError(message, this->position);
}

std::string CodeGenerator::getMessageLabel(const std::string& message) {
    if (this->messageLabels.count(message) == 0) {
        this->messageLabels[message] = this->createLabel();
    }
    return this->messageLabels[message];
}

void CodeGenerator::writePosition() {
    this->writeNumber("x1", this->position.getRow());
    this->writeNumber("x2", this->position.getColumn());
    this->writeAddress("x3", this->getMessageLabel(this->position.getFileName()));
}

std::string CodeGenerator::getErrorLabel(const std::string& message) {
    const std::string key = StatementError(message, this->position).what();
    if (this->errorLabels.count(key) != 0) {
        return this->errorLabels[key];
    }

    const std::string messageLabel = this->getMessageLabel(message);
    const std::string label = this->createLabel();
    this->errorLabels[key] = label;
    // written after the function so the normal code does not jump over it
    this->code.swap(this->errorsCode);
    this->placeLabel(label);
    this->writeAddress("x0", messageLabel);
    this->writePosition();
    this->writeCall("yox47_error");
    this->code.swap(this->errorsCode);
    return label;
}

std::string CodeGenerator::getIndexErrorLabel() {
    // the message is made by the runtime because it has the size in it
    const std::string key = StatementError("index", this->position).what();
    if (this->errorLabels.count(key) != 0) {
        return this->errorLabels[key];
    }

    const std::string label = this->createLabel();
    this->errorLabels[key] = label;
    this->code.swap(this->errorsCode);
    this->placeLabel(label);
    this->write("mov x0, x3");
    this->writePosition();
    this->writeCall("yox47_index_error");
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

void CodeGenerator::jumpIfDifferent(const std::string& label) {
    this->write("cmp x0, x1");
    this->write("b.ne " + label);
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
    this->pushedCount += 1;
}

void CodeGenerator::pop() {
    this->write("ldr x1, [sp], #16");
    this->pushedCount -= 1;
}

void CodeGenerator::popResult() {
    this->write("ldr x0, [sp], #16");
    this->pushedCount -= 1;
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
            throw this->createError("The value cannot be compiled");
        }
    }
}

void CodeGenerator::loadVariable(const size_t index) {
    this->writeVariable("ldr", "x0", index);
}

void CodeGenerator::storeVariable(const size_t index) {
    this->writeVariable("str", "x0", index);
}

void CodeGenerator::declareVariable() {
    if (this->openCalls > 0) {
        // the called function takes its arguments from the stack
        this->push();
        return;
    }
    // placed right after the other living variables
    // in the same way as in the interpreter
    this->storeVariable(this->openVariables);
    this->openVariables += 1;
}

void CodeGenerator::enterBlock() {
    this->openBlocks.push_back({this->openVariables, this->openOwners});
}

void CodeGenerator::leaveBlock() {
    const size_t oldOwners = this->openBlocks.back().second;
    this->deleteOwners(this->openOwners - oldOwners);
    this->openVariables = this->openBlocks.back().first;
    this->openOwners = oldOwners;
    this->openBlocks.pop_back();
}

void CodeGenerator::deleteOwners(const size_t count) {
    if (count == 0) {
        return;
    }
    this->writeNumber("x0", count);
    this->writeCall("yox47_delete_owners");
}

void CodeGenerator::loadFrom(const ValueType type, const std::string& address) {
    switch (type) {
        case ValueType::Size: {
            this->write("ldr x0, " + address);
            break;
        }
        case ValueType::Char: {
            // a character can be negative
            this->write("ldrsb w0, " + address);
            break;
        }
        case ValueType::Bool: {
            this->write("ldrb w0, " + address);
            break;
        }
        default: {
            this->write("ldr w0, " + address);
            break;
        }
    }
}

void CodeGenerator::storeTo(const ValueType type, const std::string& address) {
    switch (type) {
        case ValueType::Size: {
            this->write("str x1, " + address);
            break;
        }
        case ValueType::Char:
        case ValueType::Bool: {
            this->write("strb w1, " + address);
            break;
        }
        default: {
            this->write("str w1, " + address);
            break;
        }
    }
}

size_t CodeGenerator::createArray(const ValueType elementType, const size_t size) {
    this->writeNumber("x0", size);
    this->writeNumber("x1", size_t(1) << getElementShift(elementType));
    this->writeCall("yox47_create_array");
    this->declareVariable();
    this->openOwners += 1;
    return this->openVariables - 1;
}

void CodeGenerator::loadElement(const ValueType elementType, const size_t arrayIndex) {
    this->writeVariable("ldr", "x2", arrayIndex);
    // the size of the array and the address of its elements
    this->write("ldp x3, x2, [x2]");
    this->write("cmp x0, x3");
    this->write("b.hs " + this->getIndexErrorLabel());
    this->loadFrom(elementType, getElementAddress(elementType));
}

void CodeGenerator::storeElement(const ValueType elementType, const size_t arrayIndex) {
    this->writeVariable("ldr", "x2", arrayIndex);
    // the size of the array and the address of its elements
    this->write("ldp x3, x2, [x2]");
    this->write("cmp x0, x3");
    this->write("b.hs " + this->getIndexErrorLabel());
    this->storeTo(elementType, getElementAddress(elementType));
}

void CodeGenerator::createStruct(const size_t size) {
    // the same memory as for an array of bytes
    this->writeNumber("x0", size);
    this->writeNumber("x1", 1);
    this->writeCall("yox47_create_array");
    // only the address is needed
    this->write("ldr x0, [x0, #8]");
    this->declareVariable();
    this->openOwners += 1;
}

void CodeGenerator::createStructArray(const size_t size, const size_t structSize) {
    this->writeNumber("x0", size);
    this->writeNumber("x1", structSize);
    this->writeCall("yox47_create_array");
    this->declareVariable();
    this->openOwners += 1;
}

void CodeGenerator::loadElementAddress(const size_t elementSize) {
    this->write("cmp x0, x3");
    this->write("b.hs " + this->getIndexErrorLabel());
    this->writeNumber("x2", elementSize);
    this->write("madd x0, x0, x2, x1");
}

void CodeGenerator::loadStructElement(const size_t structSize) {
    this->write("ldp x3, x1, [x1]");
    this->loadElementAddress(structSize);
}

void CodeGenerator::loadPartElement(const size_t arraySize, const size_t elementSize) {
    this->writeNumber("x3", arraySize);
    this->loadElementAddress(elementSize);
}

void CodeGenerator::addOffset(const size_t offset) {
    if (offset == 0) {
        return;
    }
    if (offset <= MAX_FIELD_OFFSET) {
        this->write("add x0, x0, #" + std::to_string(offset));
        return;
    }
    this->writeNumber("x9", offset);
    this->write("add x0, x0, x9");
}

void CodeGenerator::createArrayView() {
    // a place for the size and for the address
    this->createStruct(16);
}

void CodeGenerator::loadArrayView(const size_t index, const size_t arraySize) {
    this->write("mov x1, x0");
    this->loadVariable(index);
    this->writeNumber("x2", arraySize);
    this->write("stp x2, x1, [x0]");
}

std::string CodeGenerator::getFieldAddress(const size_t offset) {
    if (offset <= MAX_FIELD_OFFSET) {
        return "[x0, #" + std::to_string(offset) + "]";
    }
    this->writeNumber("x9", offset);
    return "[x0, x9]";
}

void CodeGenerator::loadField(const ValueType type, const size_t offset) {
    this->loadFrom(type, this->getFieldAddress(offset));
}

void CodeGenerator::storeField(const ValueType type, const size_t offset) {
    this->storeTo(type, this->getFieldAddress(offset));
}

void CodeGenerator::copyStruct(const size_t size) {
    this->writeNumber("x2", size);
    this->writeCall("memmove");
}

void CodeGenerator::clearStruct(const size_t size) {
    this->writeNumber("x1", size);
    this->writeCall("bzero");
}

void CodeGenerator::loadText(const std::string& text) {
    if (this->textLabels.count(text) == 0) {
        this->textLabels[text] = this->createLabel();
    }
    this->writeAddress("x0", this->textLabels[text]);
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

void CodeGenerator::loadConsoleInput() {
    this->writeCall("yox47_cin");
}

void CodeGenerator::loadConsoleOutput() {
    this->writeCall("yox47_cout");
}

void CodeGenerator::openFile(const bool isInput) {
    this->writePosition();
    if (isInput) {
        this->writeCall("yox47_open_input");
    } else {
        this->writeCall("yox47_open_output");
    }
    this->declareVariable();
    this->openOwners += 1;
}

void CodeGenerator::read(const ValueType type) {
    this->push();
    // a second place where the runtime writes the value
    this->push();
    this->write("mov x1, sp");
    switch (type) {
        case ValueType::Int: {
            this->writeCall("yox47_read_int");
            break;
        }
        case ValueType::Size: {
            this->writeCall("yox47_read_size");
            break;
        }
        case ValueType::Float: {
            this->writeCall("yox47_read_float");
            break;
        }
        case ValueType::Char: {
            this->writeCall("yox47_read_char");
            break;
        }
        case ValueType::Bool: {
            this->writeCall("yox47_read_bool");
            break;
        }
        default: {
            throw this->createError("The value cannot be read");
        }
    }

    // only the first byte of a bool is sure to be right
    this->write("uxtb w0, w0");
    if (this->checkLabels.empty()) {
        this->write("cbz w0, " + this->getErrorLabel("Invalid input"));
    } else {
        const std::string successLabel = this->createLabel();
        this->write("cbnz w0, " + successLabel);
        // the values kept after the start of the condition are not needed
        this->writeNumber("x9",
            (this->pushedCount - this->checkLabels.back().second) * 16);
        this->write("add sp, sp, x9");
        this->jump(this->checkLabels.back().first);
        this->placeLabel(successLabel);
    }
    this->popResult();
}

void CodeGenerator::enterCheck(const std::string& failLabel) {
    this->checkLabels.push_back({failLabel, this->pushedCount});
}

void CodeGenerator::leaveCheck() {
    this->checkLabels.pop_back();
}

void CodeGenerator::print(const ValueType type) {
    // the function takes the stream first and then the value
    this->write("mov x2, x0");
    this->write("mov x0, x1");
    this->write("mov x1, x2");
    switch (type) {
        case ValueType::Int: {
            this->writeCall("yox47_print_int");
            break;
        }
        case ValueType::Char: {
            this->writeCall("yox47_print_char");
            break;
        }
        case ValueType::Bool: {
            this->writeCall("yox47_print_bool");
            break;
        }
        case ValueType::Size: {
            this->writeCall("yox47_print_size");
            break;
        }
        case ValueType::Float: {
            this->write("fmov s0, w1");
            this->writeCall("yox47_print_float");
            break;
        }
        default: {
            // only an array of char can be printed
            this->writeCall("yox47_print_text");
            break;
        }
    }
}

void CodeGenerator::enterLoop(const std::string& continueLabel, const std::string& breakLabel) {
    this->continueLabels.push_back({continueLabel, this->openOwners});
    this->breakLabels.push_back({breakLabel, this->openOwners});
}

void CodeGenerator::leaveLoop() {
    this->continueLabels.pop_back();
    this->breakLabels.pop_back();
}

void CodeGenerator::enterSwitch(const std::string& breakLabel) {
    this->breakLabels.push_back({breakLabel, this->openOwners});
}

void CodeGenerator::leaveSwitch() {
    this->breakLabels.pop_back();
}

void CodeGenerator::jumpToBreak() {
    this->deleteOwners(this->openOwners - this->breakLabels.back().second);
    this->jump(this->breakLabels.back().first);
}

void CodeGenerator::jumpToContinue() {
    this->deleteOwners(this->openOwners - this->continueLabels.back().second);
    this->jump(this->continueLabels.back().first);
}

void CodeGenerator::jumpToReturn() {
    // all arrays and files of the function die here
    if (this->openOwners > 0) {
        this->push();
        this->deleteOwners(this->openOwners);
        this->popResult();
    }
    this->jump(this->returnLabel);
}

const std::string& CodeGenerator::getFunctionLabel(const void* function) {
    if (this->functionLabels.count(function) == 0) {
        this->functionLabels[function] =
            "function_" + std::to_string(this->functionLabels.size() + 1);
    }
    return this->functionLabels[function];
}

void CodeGenerator::enterFunction(const void* function, const size_t parametersCount,
    const bool isVoid) {
    this->os << "\n" << this->getFunctionLabel(function) << ":\n";
    this->variablesCount = 0;
    this->returnLabel = this->createLabel();
    // the arguments become the first variables
    for (size_t i = 0; i < parametersCount; i++) {
        const size_t offset = 16 * (parametersCount - i);
        this->write("ldr x0, [x29, #" + std::to_string(offset) + "]");
        this->storeVariable(i);
    }
    this->openOwners = 0;
    this->openVariables = parametersCount;
    if (!isVoid) {
        // the interpreter keeps the result right after the arguments
        this->openVariables += 1;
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
        this->pushedCount -= argumentsCount;
        this->writeNumber("x9", argumentsCount * 16);
        this->write("add sp, sp, x9");
    }
}

void CodeGenerator::finish(const void* mainFunction) {
    const std::string mainName = getSymbolName("main");
    this->os << "\n.globl " << mainName << "\n" << mainName << ":\n";
    this->write("stp x29, x30, [sp, #-16]!");
    this->write("str x28, [sp, #-16]!");
    this->write("mov x28, #1");
    this->write("bl " + this->getFunctionLabel(mainFunction));
    this->write("ldr x28, [sp], #16");
    this->write("ldp x29, x30, [sp], #16");
    this->write("ret");
    this->os << this->code;
    this->code = "";

    // every text is an array, its characters are after the address
    this->os << "\n" << getDataSection() << "\n";
    for (const std::pair<const std::string, std::string>& text : this->textLabels) {
        this->os << ".p2align 3\n" << text.second << ":\n";
        this->os << "    .quad " << text.first.size() << "\n";
        this->os << "    .quad " << text.second << " + 16\n";
        for (size_t i = 0; i < text.first.size(); i++) {
            this->os << "    .byte " << int(text.first[i]) << "\n";
        }
    }

    this->os << "\n" << getTextSection() << "\n";
    for (const std::pair<const std::string, std::string>& message : this->messageLabels) {
        this->os << message.second << ":\n    .asciz \"" << message.first << "\"\n";
    }
    this->os << getAssemblyEnd();
}
