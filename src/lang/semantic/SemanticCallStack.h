#pragma once

#include <vector>
#include <cstddef>

#include "src/lang/semantic/semantic_variable/SemanticVariableBase.h"
#include "src/lang/utils/heterogeneous_vector/HeterogeneousVector.hpp"


class SemanticCallStack {
private:
    // the variables of all called functions
    // placed one after another
    HeterogeneousVector<SemanticVariableBase> variables;
    // where the variables of every called function start
    std::vector<size_t> frameStarts;

    size_t getCurrentFrameStart() const;

public:
    // the last pushed variables become
    // the arguments of the called function
    void pushFrame(const size_t argumentsCount);
    void popFrame();

    void pushVariable(const SemanticVariableBase& variable);
    // the stack deletes the given variable
    void pushVariable(SemanticVariableBase* variable);
    // the index is counted from the start of the current function
    SemanticVariableBase& getVariable(const size_t index);

    // a block remembers the count when it starts
    // and goes back to it when it ends
    size_t getVariablesCount() const;
    void popVariablesTo(const size_t variablesCount);

    size_t getFramesCount() const;
    bool isEmpty() const;
};
