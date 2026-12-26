#include "src/statement/block/Block.h"


Block::Block(const HeterogeneousVector<StatementBase>& blockBody):
    StatementBase() {
    this->blockBody = blockBody;
}

StatementResult Block::execute() {
    return this->executeStatements(this->blockBody);
}

StatementBase* Block::clone() const {
    return new Block(*this);
}

StatementType Block::getStatementType() const {
    return StatementType::Block;
}
