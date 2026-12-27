#include <cstdlib>
#include <iostream>

#include "src/statement/StatementError.h"
#include "src/expression/stream/stream_os/StreamOs.h"
#include "src/semantic/semantic_variable/SemanticVariable.hpp"


// the functions called by the compiled programs
// everything is printed in the same way as in the interpreter
extern "C" {

const StreamBase* yox47_cout() {
    static const StreamOs console(std::cout);
    return &console;
}

void yox47_print_int(const StreamBase* stream, const int value) {
    stream->writeValue(SemanticVariable<int>(value));
}

void yox47_print_size(const StreamBase* stream, const size_t value) {
    stream->writeValue(SemanticVariable<size_t>(value));
}

void yox47_print_float(const StreamBase* stream, const float value) {
    stream->writeValue(SemanticVariable<float>(value));
}

void yox47_print_char(const StreamBase* stream, const char value) {
    stream->writeValue(SemanticVariable<char>(value));
}

void yox47_print_bool(const StreamBase* stream, const bool value) {
    stream->writeValue(SemanticVariable<bool>(value));
}

void yox47_error(const char* message, const size_t row, const size_t column) {
    std::cerr << StatementError(message, row, column).what() << std::endl;
    std::exit(1);
}

}
