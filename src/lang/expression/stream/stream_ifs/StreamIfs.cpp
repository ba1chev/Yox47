#include <stdexcept>

#include "src/lang/expression/stream/stream_ifs/StreamIfs.h"


StreamIfs::StreamIfs(const std::string& fileName): StreamBase(), ifs(fileName) {
    if (!this->ifs.is_open()) {
        throw std::runtime_error("Cannot open the file '" + fileName + "'");
    }
}

void StreamIfs::readValue(SemanticVariableBase& value) const {
    this->ifs >> value;
}

void StreamIfs::write(std::ostream& os) const {
    os << "[IFSTREAM]";
}

ExpressionBase<const StreamBase*>* StreamIfs::clone() const {
    throw std::runtime_error("An opened file cannot be copied");
}

StreamType StreamIfs::getStreamType() const {
    return StreamType::Ifs;
}
