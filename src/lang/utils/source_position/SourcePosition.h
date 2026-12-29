#pragma once

#include <string>
#include <cstddef>


// a place in the source code
class SourcePosition {
private:
    // empty for the file which was started
    std::string fileName = "";
    // zero if the place is not known
    size_t row = 0;
    size_t column = 0;

public:
    SourcePosition() = default;
    SourcePosition(const std::string& fileName, const size_t row, const size_t column);

    const std::string& getFileName() const;
    size_t getRow() const;
    size_t getColumn() const;
    bool isKnown() const;
    // the end of every error message
    std::string getText() const;
};
