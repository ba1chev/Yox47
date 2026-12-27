#include "src/lang/expression/stream/stream_is/StreamIs.h"


StreamIs::StreamIs(std::istream& is): StreamBase(), is(is) {}

void StreamIs::readValue(SemanticVariableBase& value) const {
    this->is >> value;
}

void StreamIs::write(std::ostream& os) const {
    os << "[ISTREAM]";
}

ExpressionBase<const StreamBase*>* StreamIs::clone() const {
    return new StreamIs(*this);
}

StreamType StreamIs::getStreamType() const {
    return StreamType::Is;
}

void StreamIs::compile(CodeGenerator& generator) const {
    // the parser makes this stream only for the console
    generator.loadConsoleInput();
}
