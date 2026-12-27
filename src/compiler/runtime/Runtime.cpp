#include <string>
#include <vector>
#include <cstdlib>
#include <iostream>

#include "src/statement/StatementError.h"
#include "src/expression/stream/stream_os/StreamOs.h"
#include "src/semantic/semantic_variable/SemanticVariable.hpp"


// the functions called by the compiled programs
// everything is printed in the same way as in the interpreter
// an array is its size and then all elements one after another
static std::vector<size_t*> arrays;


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

// the text can be shorter than the array
void yox47_print_text(const StreamBase* stream, const size_t* array) {
    const char* elements = (const char*)(array + 1);
    std::string text = "";
    for (size_t i = 0; i < array[0] && elements[i] != '\0'; i++) {
        text += elements[i];
    }
    stream->writeValue(SemanticVariable<std::string>(text));
}

// all elements are zero at the start
size_t* yox47_create_array(const size_t size, const size_t elementSize) {
    size_t* array = (size_t*)std::calloc(1, sizeof(size_t) + size * elementSize);
    if (!array) {
        std::cerr << "There is no memory for the array" << std::endl;
        std::exit(1);
    }
    array[0] = size;
    arrays.push_back(array);
    return array;
}

// the last created arrays die first
void yox47_delete_arrays(const size_t count) {
    for (size_t i = 0; i < count; i++) {
        std::free(arrays.back());
        arrays.pop_back();
    }
}

void yox47_error(const char* message, const size_t row, const size_t column) {
    std::cerr << StatementError(message, row, column).what() << std::endl;
    std::exit(1);
}

void yox47_index_error(const size_t size, const size_t row, const size_t column) {
    const std::string message = "The index is outside of the array with size " +
        std::to_string(size);
    yox47_error(message.c_str(), row, column);
}

}
