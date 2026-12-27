#include <stdexcept>

#include "src/parser/parsed_function/ParsedFunction.h"


ParsedFunction::ParsedFunction(const std::string& name, const ParsedExpressionType returnType,
    const std::vector<SemanticSymbol>& parameters,
    StatementBase* function, const size_t bodyPosition) {
    if (!function) {
        throw std::runtime_error("Nullptr detected");
    }
    this->name = name;
    this->returnType = returnType;
    this->parameters = parameters;
    this->function = function;
    this->bodyPosition = bodyPosition;
}

const std::string& ParsedFunction::getName() const {
    return this->name;
}

ParsedExpressionType ParsedFunction::getReturnType() const {
    return this->returnType;
}

const std::vector<SemanticSymbol>& ParsedFunction::getParameters() const {
    return this->parameters;
}

StatementBase* ParsedFunction::getFunction() const {
    return this->function;
}

size_t ParsedFunction::getBodyPosition() const {
    return this->bodyPosition;
}
