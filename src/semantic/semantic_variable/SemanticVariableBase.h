#pragma once


// not a template so variables of different
// types can be stored in the same stack
class SemanticVariableBase {
public:
    // reading the value as any of the types
    virtual operator int() const = 0;
    virtual operator float() const = 0;
    virtual operator char() const = 0;
    virtual operator bool() const = 0;

    virtual SemanticVariableBase* clone() const = 0;
    virtual ~SemanticVariableBase() = default;
};
