#include <stdexcept>

#include "src/lang/semantic/SemanticCallStack.h"


// stopping an endless recursion before the memory is over
static const size_t MAX_FRAMES_COUNT = 1000;


size_t SemanticCallStack::getCurrentFrameStart() const {
    if (this->frameStarts.empty()) {
        throw std::runtime_error("There is no called function");
    }
    return this->frameStarts.back();
}

void SemanticCallStack::pushFrame(const size_t argumentsCount) {
    if (this->frameStarts.size() >= MAX_FRAMES_COUNT) {
        throw std::runtime_error("Stack overflow");
    }

    // the first function has nobody to take arguments from
    size_t availableCount = 0;
    if (!this->frameStarts.empty()) {
        availableCount = this->variables.getSize() - this->getCurrentFrameStart();
    }
    if (argumentsCount > availableCount) {
        throw std::runtime_error("Not enough arguments");
    }
    this->frameStarts.push_back(this->variables.getSize() - argumentsCount);
}

void SemanticCallStack::popFrame() {
    this->popVariablesTo(this->getCurrentFrameStart());
    this->frameStarts.pop_back();
}

void SemanticCallStack::pushVariable(const SemanticVariableBase& variable) {
    // a variable cannot live outside of a function
    this->getCurrentFrameStart();
    this->variables.pushBack(variable);
}

void SemanticCallStack::pushVariable(SemanticVariableBase* variable) {
    if (this->frameStarts.empty()) {
        delete variable;
        throw std::runtime_error("There is no called function");
    }
    this->variables.pushBack(variable);
}

SemanticVariableBase& SemanticCallStack::getVariable(const size_t index) {
    return this->variables[this->getCurrentFrameStart() + index];
}

size_t SemanticCallStack::getVariablesCount() const {
    return this->variables.getSize();
}

void SemanticCallStack::popVariablesTo(const size_t variablesCount) {
    // the variables of the other functions must stay untouched
    if (variablesCount < this->getCurrentFrameStart() ||
        variablesCount > this->variables.getSize()) {
        throw std::runtime_error("Invalid count of variables");
    }
    while (this->variables.getSize() > variablesCount) {
        this->variables.popBack();
    }
}

size_t SemanticCallStack::getFramesCount() const {
    return this->frameStarts.size();
}

bool SemanticCallStack::isEmpty() const {
    return this->frameStarts.empty();
}
