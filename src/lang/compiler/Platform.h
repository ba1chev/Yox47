#pragma once

#include <string>
#include <vector>


// everything which is different on macOS and on Linux
// the instructions are the same because both work on arm64

// the name of a function from C++ in the assembly
std::string getSymbolName(const std::string& functionName);
// the two parts of an address
std::string getPageAddress(const std::string& label);
std::string getPageOffset(const std::string& label);

// the parts of the assembly file
std::string getCodeSection();
// constants which keep addresses
std::string getDataSection();
std::string getTextSection();
// written after everything else
std::string getAssemblyEnd();

std::string getExecutablePath();
// the arguments of clang++ which are needed only here
std::vector<std::string> getLinkArguments();
