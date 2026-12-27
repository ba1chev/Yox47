#pragma once

#include <string>
#include <fstream>

#include "src/lang/expression/stream/StreamBase.h"


// a file opened for writing, the old content is deleted
// closed when the object is deleted
class StreamOfs: public StreamBase {
private:
    // writing changes only the position in the file
    mutable std::ofstream ofs;

public:
    StreamOfs(const std::string& fileName);

    void writeValue(const SemanticVariableBase& value) const override;
    void write(std::ostream& os) const override;
    // an error because an opened file cannot be copied
    ExpressionBase* clone() const override;
    StreamType getStreamType() const override;
};
