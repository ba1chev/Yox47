#pragma once

#include "src/lang/expression/stream/StreamBase.h"
#include "src/lang/semantic/semantic_variable/SemanticVariable.hpp"


// the only variable which owns its stream
// so the file is closed when the variable dies
class SemanticFile: public SemanticVariable<const StreamBase*> {
public:
    SemanticFile(const StreamBase* file);
    // two owners would delete the same file
    SemanticFile(const SemanticFile& other) = delete;
    SemanticFile& operator = (const SemanticFile& other) = delete;
    ~SemanticFile() override;

    SemanticVariableBase* clone() const override;
};
