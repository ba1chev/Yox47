#pragma once

#include <string>
#include <fstream>

#include "src/lang/expression/stream/StreamBase.h"


// a file opened for reading
// closed when the object is deleted
class StreamIfs: public StreamBase {
private:
    // reading changes only the position in the file
    mutable std::ifstream ifs;

public:
    StreamIfs(const std::string& fileName);

    void readValue(SemanticVariableBase& value) const override;
    void write(std::ostream& os) const override;
    // an error because an opened file cannot be copied
    ExpressionBase* clone() const override;
    StreamType getStreamType() const override;
};
