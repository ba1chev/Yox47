#include <stdexcept>

#include "src/lang/expression/stream/stream_ofs/StreamOfs.h"


StreamOfs::StreamOfs(const std::string& fileName): StreamBase(), ofs(fileName) {
    if (!this->ofs.is_open()) {
        throw std::runtime_error("Cannot open the file '" + fileName + "'");
    }
}

void StreamOfs::writeValue(const SemanticVariableBase& value) const {
    this->ofs << value;
}

void StreamOfs::write(std::ostream& os) const {
    os << "[OFSTREAM]";
}

ExpressionBase<const StreamBase*>* StreamOfs::clone() const {
    throw std::runtime_error("An opened file cannot be copied");
}

StreamType StreamOfs::getStreamType() const {
    return StreamType::Ofs;
}
