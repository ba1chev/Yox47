#pragma once

#include <string>

#include "src/lang/program/Program.h"


// makes an executable file from a parsed program
class Compiler {
private:
    // linked to every compiled program, placed next to the compiler
    std::string runtimeName = "";

    // clang makes machine code from the assembly
    void link(const std::string& assemblyName, const std::string& outputName) const;

public:
    Compiler();

    // the assembly stays in a file with .s at the end
    void compile(Program& program, const std::string& outputName) const;
};
