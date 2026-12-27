#include <string>
#include <fstream>
#include <iostream>

#include "src/lang/lexer/Lexer.h"
#include "src/lang/parser/Parser.h"
#include "src/lang/compiler/Compiler.h"


int main(int argc, char** argv) {
    // yox47 <file> runs the program directly
    // yox47 -c <file> <output> makes an executable file
    const bool isCompiled = argc == 4 && std::string(argv[1]) == "-c";
    if (argc != 2 && !isCompiled) {
        std::cerr << "Usage: yox47 <file>" << std::endl;
        std::cerr << "       yox47 -c <file> <output>" << std::endl;
        return 1;
    }

    try {
        std::string fileName = argv[1];
        if (isCompiled) {
            fileName = argv[2];
        }
        std::ifstream ifs(fileName);
        if (!ifs.is_open()) {
            throw std::runtime_error("File cannot be opened");
        }

        Lexer lexer(ifs);
        Parser parser(lexer.tokenize());
        Program program = parser.parse();
        if (isCompiled) {
            if (fileName == argv[3]) {
                throw std::runtime_error("The output must be another file");
            }
            Compiler().compile(program, argv[3]);
            return 0;
        }
        return program.run();
    } catch (const std::exception& error) {
        std::cerr << error.what() << std::endl;
        return 1;
    }
}
