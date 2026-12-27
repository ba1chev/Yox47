#pragma once

#include <string>

#include "src/lang/compiler/CodeGenerator.h"
#include "src/lang/statement/StatementBase.h"
#include "src/lang/expression/ExpressionBase.hpp"
#include "src/lang/expression/stream/StreamType.h"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


// var ifstream_t ifs = open("...")
// the opened file is placed on the top of the stack
class StreamOpen: public StatementBase {
private:
    std::string fileName = "";
    // set only when the name is in an array, not owned
    ExpressionBase<SemanticArrayBase*>* fileNameArray = nullptr;
    StreamType streamType;

public:
    // only Ifs and Ofs can be opened
    StreamOpen(const std::string& fileName, const StreamType streamType);
    StreamOpen(ExpressionBase<SemanticArrayBase*>* fileNameArray,
        const StreamType streamType);

    StatementResult execute(SemanticCallStack& stack) override;
    void compile(CodeGenerator& generator) override;
    StatementBase* clone() const override;
    StatementType getStatementType() const override;
};
