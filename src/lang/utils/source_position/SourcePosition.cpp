#include "src/lang/utils/source_position/SourcePosition.h"


SourcePosition::SourcePosition(const std::string& fileName,
    const size_t row, const size_t column) {
    this->fileName = fileName;
    this->row = row;
    this->column = column;
}

const std::string& SourcePosition::getFileName() const {
    return this->fileName;
}

size_t SourcePosition::getRow() const {
    return this->row;
}

size_t SourcePosition::getColumn() const {
    return this->column;
}

bool SourcePosition::isKnown() const {
    return this->row != 0;
}

std::string SourcePosition::getText() const {
    std::string text = "";
    if (!this->fileName.empty()) {
        text += " in \"" + this->fileName + "\"";
    }
    return text + " at row " + std::to_string(this->row) +
        ", column " + std::to_string(this->column);
}
