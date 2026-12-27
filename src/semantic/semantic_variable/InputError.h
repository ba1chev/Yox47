#pragma once

#include <stdexcept>


// the read text is not a value of the wanted type
// or there is nothing more to read
class InputError: public std::runtime_error {
public:
    InputError();
};
