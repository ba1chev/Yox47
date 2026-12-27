#pragma once

#include "src/expression/stream/StreamBase.h"


class StreamOs: public StreamBase {
private:
    // not owned by the class, for example std::cout
    std::ostream& os;

public:
    StreamOs(std::ostream& os);

    void writeValue(const SemanticVariableBase& value) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    StreamType getStreamType() const override;
};
