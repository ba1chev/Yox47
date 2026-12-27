#include <stdexcept>

#include "src/lang/statement/stream_open/StreamOpen.h"
#include "src/lang/semantic/semantic_file/SemanticFile.h"
#include "src/lang/expression/stream/stream_ifs/StreamIfs.h"
#include "src/lang/expression/stream/stream_ofs/StreamOfs.h"


StreamOpen::StreamOpen(const std::string& fileName, const StreamType streamType):
    StatementBase() {
    if (streamType != StreamType::Ifs && streamType != StreamType::Ofs) {
        throw std::runtime_error("Only a file can be opened");
    }
    this->fileName = fileName;
    this->streamType = streamType;
}

StreamOpen::StreamOpen(ExpressionBase<SemanticArrayBase*>* fileNameArray,
    const StreamType streamType): StreamOpen("", streamType) {
    if (!fileNameArray) {
        throw std::runtime_error("Nullptr detected");
    }
    this->fileNameArray = fileNameArray;
}

StatementResult StreamOpen::execute(SemanticCallStack& stack) {
    std::string currentName = this->fileName;
    if (this->fileNameArray) {
        currentName = this->fileNameArray->evaluate(stack)->getText();
    }
    if (this->streamType == StreamType::Ifs) {
        stack.pushVariable(new SemanticFile(new StreamIfs(currentName)));
    } else {
        stack.pushVariable(new SemanticFile(new StreamOfs(currentName)));
    }
    return StatementResult::Normal;
}

StatementBase* StreamOpen::clone() const {
    return new StreamOpen(*this);
}

StatementType StreamOpen::getStatementType() const {
    return StatementType::StreamOpen;
}

void StreamOpen::compile(CodeGenerator& generator) {
    if (this->fileNameArray) {
        this->fileNameArray->compile(generator);
    } else {
        generator.loadText(this->fileName);
    }
    generator.openFile(this->streamType == StreamType::Ifs);
}
