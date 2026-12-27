#include "src/lang/expression/stream/stream_os/StreamOs.h"


StreamOs::StreamOs(std::ostream& os): StreamBase(), os(os) {}

void StreamOs::writeValue(const SemanticVariableBase& value) const {
    this->os << value;
}

void StreamOs::write(std::ostream& os) const {
    os << "[OSTREAM]";
}

ExpressionBase<const StreamBase*>* StreamOs::clone() const {
    return new StreamOs(*this);
}

StreamType StreamOs::getStreamType() const {
    return StreamType::Os;
}

void StreamOs::compile(CodeGenerator& generator) const {
    // the parser makes this stream only for the console
    generator.loadConsoleOutput();
}
