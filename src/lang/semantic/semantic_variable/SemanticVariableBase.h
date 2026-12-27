#pragma once

#include <cstddef>
#include <iostream>


// not a template so variables of different
// types can be stored in the same stack
class SemanticVariableBase {
public:
    // reading the value as any of the types
    virtual operator int() const = 0;
    virtual operator size_t() const = 0;
    virtual operator float() const = 0;
    virtual operator char() const = 0;
    virtual operator bool() const = 0;

    // used by the operators << and >>
    virtual void write(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;

    virtual SemanticVariableBase* clone() const = 0;
    virtual ~SemanticVariableBase() = default;

    friend std::ostream& operator << (std::ostream& os, const SemanticVariableBase& variable);
    friend std::istream& operator >> (std::istream& is, SemanticVariableBase& variable);
};
