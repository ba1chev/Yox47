#include <fstream>
#include <stdexcept>
#include <system_error>

#include "src/lang/lexer/Lexer.h"
#include "src/lang/importer/Importer.h"


static std::runtime_error createError(const std::string& message, const Token& token) {
    return std::runtime_error(message + token.getPosition().getText());
}


std::vector<Token> Importer::tokenize(const std::string& fileName) {
    this->files.clear();
    this->tokens.clear();
    this->readFile(fileName, "");
    return this->tokens;
}

bool Importer::isRead(const std::filesystem::path& file) const {
    for (const std::filesystem::path& programFile : this->files) {
        // the same file can be written in different ways
        // there is an error only if one of them does not exist
        std::error_code error;
        if (std::filesystem::equivalent(programFile, file, error)) {
            return true;
        }
    }
    return false;
}

void Importer::readFile(const std::filesystem::path& file, const std::string& name) {
    std::ifstream ifs(file);
    if (!ifs.is_open()) {
        throw std::runtime_error("File cannot be opened");
    }
    // before its imports, because one of them can import it again
    this->files.push_back(file);

    const std::vector<Token> fileTokens = Lexer(ifs, name).tokenize();
    size_t position = 0;
    while (fileTokens[position].getTokenType() == TokenType::Import) {
        // there is always a next token until the end of the file
        const Token& nameToken = fileTokens[position + 1];
        if (nameToken.getTokenType() != TokenType::StringLiteral) {
            throw createError("Expected the name of a file in quotes", nameToken);
        }
        const Token& endToken = fileTokens[position + 2];
        if (endToken.getTokenType() != TokenType::Semicolon) {
            throw createError("Expected ';'", endToken);
        }
        this->importFile(nameToken);
        position += 3;
    }
    this->tokens.insert(this->tokens.end(), fileTokens.begin() + position, fileTokens.end());
}

void Importer::importFile(const Token& nameToken) {
    this->checkName(nameToken);
    const std::filesystem::path importingFile = nameToken.getPosition().getFileName();
    const std::filesystem::path name =
        (importingFile.parent_path() / nameToken.getTokenValue()).lexically_normal();
    const std::filesystem::path file = this->files[0].parent_path() / name;

    // a directory can be opened as well, but there is nothing to read
    std::error_code error;
    if (!std::filesystem::is_regular_file(file, error) || !std::ifstream(file).is_open()) {
        throw createError("The file '" + name.string() + "' cannot be opened", nameToken);
    }
    if (!this->isRead(file)) {
        this->readFile(file, name.string());
    }
}

void Importer::checkName(const Token& nameToken) const {
    const std::string& name = nameToken.getTokenValue();
    if (name.empty()) {
        throw createError("The name of the file is empty", nameToken);
    }
    // the names are written in quotes in the errors and in the assembly
    for (const char symbol : name) {
        if (symbol == '"' || symbol == '\\' || (symbol >= 0 && symbol < ' ')) {
            throw createError("The name of a file cannot have quotes, "
                "backslashes or new lines", nameToken);
        }
    }
}
