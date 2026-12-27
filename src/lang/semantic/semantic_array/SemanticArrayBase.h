#pragma once

#include <string>
#include <cstddef>

#include "src/lang/semantic/semantic_variable/SemanticVariable.hpp"


// not a template so arrays of different
// types can be passed in the same way
// the value of an array is the array itself, so a parameter
// can point to it without copying the elements
class SemanticArrayBase: public SemanticVariable<SemanticArrayBase*> {
public:
    SemanticArrayBase();
    SemanticArrayBase(const SemanticArrayBase& other) = delete;
    SemanticArrayBase& operator = (const SemanticArrayBase& other) = delete;

    static void checkIndex(const size_t index, const size_t size);
    virtual size_t getSize() const = 0;
    // only for an array which does not own its elements
    virtual void setAddress(char* address) = 0;
    // works only for an array of char
    virtual std::string getText() const;
    void write(std::ostream& os) const override;
    SemanticVariableBase* clone() const override;
};
