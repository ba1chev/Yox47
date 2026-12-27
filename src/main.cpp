#include <vector>
#include <fstream>
#include <iostream>

#include "src/lexer/Lexer.h"


int main() {
    std::ifstream ifs("src/test.txt");
    if (!ifs.is_open()) {
        throw std::runtime_error("File cannot be opened");
    }

    Lexer lexer(ifs);
    std::vector<Token> tokens = lexer.tokenize();
    for (size_t i = 0; i < tokens.size(); i++) {
        std::cout << tokens[i] << std::endl;
    }

    ifs.close();
    return 0;
}