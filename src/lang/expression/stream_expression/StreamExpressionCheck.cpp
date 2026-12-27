#include <stdexcept>

#include "src/lang/semantic/semantic_variable/InputError.h"
#include "src/lang/expression/stream_expression/StreamExpressionCheck.h"


StreamExpressionCheck::StreamExpressionCheck(ExpressionBase<const StreamBase*>* input):
    ExpressionBase() {
    if (!input) {
        throw std::runtime_error("Nullptr detected");
    }
    this->input = input;
}

bool StreamExpressionCheck::evaluate(SemanticCallStack& stack) const {
    // all other errors still stop the program
    try {
        this->input->evaluate(stack);
        return true;
    } catch (const InputError&) {
        return false;
    }
}

void StreamExpressionCheck::write(std::ostream& os) const {
    os << "(bool)" << *this->input;
}

ExpressionBase<bool>* StreamExpressionCheck::clone() const {
    return new StreamExpressionCheck(*this);
}

ExpressionType StreamExpressionCheck::getExpessionType() const {
    return ExpressionType::StreamExpression;
}

void StreamExpressionCheck::compile(CodeGenerator& generator) const {
    const std::string failLabel = generator.createLabel();
    const std::string endLabel = generator.createLabel();
    generator.enterCheck(failLabel);
    this->input->compile(generator);
    generator.leaveCheck();
    generator.loadNumber(ValueType::Bool, 1);
    generator.jump(endLabel);
    generator.placeLabel(failLabel);
    generator.loadNumber(ValueType::Bool, 0);
    generator.placeLabel(endLabel);
}
