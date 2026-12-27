#pragma once


// not a template so variables of different
// types can be stored in the same stack
class SemanticVariableBase {
public:
    virtual SemanticVariableBase* clone() const = 0;
    virtual ~SemanticVariableBase() = default;
};
