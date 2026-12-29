#pragma once

#include <string>
#include <vector>
#include <filesystem>

#include "src/lang/lexer/token/Token.h"


// reads a program together with all files imported by it
class Importer {
private:
    // the started file is the first one
    std::vector<std::filesystem::path> files;
    std::vector<Token> tokens;

    // the name is empty for the started file
    void readFile(const std::filesystem::path& file, const std::string& name);
    // the name in the import is relative to the file where it is written
    void importFile(const Token& nameToken);
    void checkName(const Token& nameToken) const;

public:
    // every file is read only once, even if the files import each other
    // the imported files are before the ones which need them
    // and each of them ends with its own end of file
    std::vector<Token> tokenize(const std::string& fileName);
    // checking if this is one of the files of the program
    bool isRead(const std::filesystem::path& file) const;
};
