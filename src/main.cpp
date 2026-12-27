#include <fstream>
#include <iostream>

#include "src/lexer/Lexer.h"
#include "src/parser/Parser.h"


int main() {
    try {
        std::ifstream ifs("src/test.txt");
        if (!ifs.is_open()) {
            throw std::runtime_error("File cannot be opened");
        }

        Lexer lexer(ifs);
        Parser parser(lexer.tokenize());
        Program program = parser.parse();
        return program.run();
    } catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return 1;
    }
}
