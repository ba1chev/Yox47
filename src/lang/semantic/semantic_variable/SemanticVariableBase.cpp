#include "src/lang/semantic/semantic_variable/SemanticVariableBase.h"


std::ostream& operator << (std::ostream& os, const SemanticVariableBase& variable) {
    variable.write(os);
    return os;
}

std::istream& operator >> (std::istream& is, SemanticVariableBase& variable) {
    variable.read(is);
    return is;
}
