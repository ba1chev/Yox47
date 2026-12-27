#include "src/lang/statement/block/Block.h"


Block::Block(const HeterogeneousVector<StatementBase>& blockBody):
    StatementBase() {
    this->blockBody = blockBody;
}

StatementResult Block::execute(SemanticCallStack& stack) {
    return this->executeStatements(this->blockBody, stack);
}

StatementBase* Block::clone() const {
    return new Block(*this);
}

StatementType Block::getStatementType() const {
    return StatementType::Block;
}

void Block::compile(CodeGenerator& generator) {
    this->compileStatements(this->blockBody, generator);
}
