#include "src/lang/statement/loop/loop_while/LoopWhile.h"


LoopWhile::LoopWhile(ExpressionBase<bool>* conditionExpression,
    const HeterogeneousVector<StatementBase>& loopBody):
        LoopBase(conditionExpression, loopBody) {}

StatementResult LoopWhile::execute(SemanticCallStack& stack) {
    while (this->conditionExpression->evaluate(stack)) {
        const StatementResult result = this->executeStatements(this->loopBody, stack);
        // a continue needs no handling because the
        // rest of the body is already skipped
        if (result == StatementResult::Break) {
            break;
        }
        if (result == StatementResult::Return) {
            return result;
        }
    }
    return StatementResult::Normal;
}

StatementBase* LoopWhile::clone() const {
    return new LoopWhile(*this);
}

LoopType LoopWhile::getLoopType() const {
    return LoopType::While;
}

void LoopWhile::compile(CodeGenerator& generator) {
    const std::string startLabel = generator.createLabel();
    const std::string endLabel = generator.createLabel();
    generator.placeLabel(startLabel);
    this->conditionExpression->compile(generator);
    generator.jumpIfFalse(endLabel);
    generator.enterLoop(startLabel, endLabel);
    this->compileStatements(this->loopBody, generator);
    generator.leaveLoop();
    generator.jump(startLabel);
    generator.placeLabel(endLabel);
}
