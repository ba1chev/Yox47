#include <string>
#include <vector>
#include <cstdlib>
#include <iostream>

#include "src/lang/compiler/ValueType.hpp"
#include "src/lang/statement/StatementError.h"
#include "src/lang/semantic/semantic_file/SemanticFile.h"
#include "src/lang/expression/stream/stream_is/StreamIs.h"
#include "src/lang/expression/stream/stream_os/StreamOs.h"
#include "src/lang/semantic/semantic_variable/InputError.h"
#include "src/lang/expression/stream/stream_ifs/StreamIfs.h"
#include "src/lang/expression/stream/stream_ofs/StreamOfs.h"
#include "src/lang/semantic/semantic_variable/SemanticVariable.hpp"


// the functions called by the compiled programs
// everything is printed in the same way as in the interpreter

// something which dies at the end of a block
// only one of the pointers is set
struct Owner {
public:
    // the size of the array, the address of the first element
    // and then all elements one after another
    size_t* array;
    SemanticFile* file;
};

static std::vector<Owner> owners;

static void deleteLastOwner() {
    std::free(owners.back().array);
    // the file is closed here
    delete owners.back().file;
    owners.pop_back();
}

// the text can be shorter than the array
static std::string getText(const size_t* array) {
    const char* elements = (const char*)array[1];
    std::string text = "";
    for (size_t i = 0; i < array[0] && elements[i] != '\0'; i++) {
        text += elements[i];
    }
    return text;
}

// returning false if the input is wrong
template <class T>
static bool readValue(const StreamBase* stream, size_t* result) {
    SemanticVariable<T> value(T{});
    try {
        stream->readValue(value);
    } catch (const InputError&) {
        return false;
    }
    *result = getNumberBits<T>(value.getValue());
    return true;
}


extern "C" {

const StreamBase* yox47_cin() {
    static const StreamIs console(std::cin);
    return &console;
}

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

void yox47_print_text(const StreamBase* stream, const size_t* array) {
    stream->writeValue(SemanticVariable<std::string>(getText(array)));
}

// all elements are zero at the start
size_t* yox47_create_array(const size_t size, const size_t elementSize) {
    size_t* array = (size_t*)std::calloc(1, 2 * sizeof(size_t) + size * elementSize);
    if (!array) {
        std::cerr << "There is no memory for the array" << std::endl;
        std::exit(1);
    }
    array[0] = size;
    array[1] = (size_t)(array + 2);
    owners.push_back({array, nullptr});
    return array;
}

// the last created ones die first
void yox47_delete_owners(const size_t count) {
    for (size_t i = 0; i < count; i++) {
        deleteLastOwner();
    }
}

void yox47_error(const char* message, const size_t row, const size_t column,
    const char* fileName) {
    // everything written in the files must stay there
    while (!owners.empty()) {
        deleteLastOwner();
    }
    std::cerr << StatementError(message, SourcePosition(fileName, row, column)).what() << std::endl;
    std::exit(1);
}

void yox47_index_error(const size_t size, const size_t row, const size_t column,
    const char* fileName) {
    const std::string message = "The index is outside of the array with size " +
        std::to_string(size);
    yox47_error(message.c_str(), row, column, fileName);
}

const StreamBase* yox47_open_input(const size_t* name, const size_t row, const size_t column,
    const char* fileName) {
    try {
        SemanticFile* file = new SemanticFile(new StreamIfs(getText(name)));
        owners.push_back({nullptr, file});
        return file->getValue();
    } catch (const std::exception& error) {
        yox47_error(error.what(), row, column, fileName);
    }
    return nullptr;
}

const StreamBase* yox47_open_output(const size_t* name, const size_t row, const size_t column,
    const char* fileName) {
    try {
        SemanticFile* file = new SemanticFile(new StreamOfs(getText(name)));
        owners.push_back({nullptr, file});
        return file->getValue();
    } catch (const std::exception& error) {
        yox47_error(error.what(), row, column, fileName);
    }
    return nullptr;
}

bool yox47_read_int(const StreamBase* stream, size_t* result) {
    return readValue<int>(stream, result);
}

bool yox47_read_size(const StreamBase* stream, size_t* result) {
    return readValue<size_t>(stream, result);
}

bool yox47_read_float(const StreamBase* stream, size_t* result) {
    return readValue<float>(stream, result);
}

bool yox47_read_char(const StreamBase* stream, size_t* result) {
    return readValue<char>(stream, result);
}

bool yox47_read_bool(const StreamBase* stream, size_t* result) {
    return readValue<bool>(stream, result);
}

}
