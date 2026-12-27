#include "src/lang/semantic/semantic_variable/InputError.h"


InputError::InputError():
    std::runtime_error("Invalid input") {}
