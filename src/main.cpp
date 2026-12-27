#include <string>
#include <fstream>
#include <iostream>

#include "src/lexer/Lexer.h"
#include "src/parser/Parser.h"


int main(int argc, char** argv) {
    try {
        // the program can be given as an argument
        std::string fileName = "src/test.txt";
        if (argc > 1) {
            fileName = argv[1];
        }

        std::ifstream ifs(fileName);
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
