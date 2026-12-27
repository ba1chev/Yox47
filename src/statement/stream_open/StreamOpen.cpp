#include <stdexcept>

#include "src/statement/stream_open/StreamOpen.h"
#include "src/semantic/semantic_file/SemanticFile.h"
#include "src/expression/stream/stream_ifs/StreamIfs.h"
#include "src/expression/stream/stream_ofs/StreamOfs.h"


StreamOpen::StreamOpen(const std::string& fileName, const StreamType streamType):
    StatementBase() {
    if (streamType != StreamType::Ifs && streamType != StreamType::Ofs) {
        throw std::runtime_error("Only a file can be opened");
    }
    this->fileName = fileName;
    this->streamType = streamType;
}

StatementResult StreamOpen::execute(SemanticCallStack& stack) {
    if (this->streamType == StreamType::Ifs) {
        stack.pushVariable(new SemanticFile(new StreamIfs(this->fileName)));
    } else {
        stack.pushVariable(new SemanticFile(new StreamOfs(this->fileName)));
    }
    return StatementResult::Normal;
}

StatementBase* StreamOpen::clone() const {
    return new StreamOpen(*this);
}

StatementType StreamOpen::getStatementType() const {
    return StatementType::StreamOpen;
}
