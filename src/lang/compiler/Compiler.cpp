#include <vector>
#include <spawn.h>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <sys/wait.h>
#include <filesystem>

#include "src/lang/compiler/Compiler.h"
#include "src/lang/compiler/Platform.h"
#include "src/lang/compiler/CodeGenerator.h"


extern char** environ;


Compiler::Compiler() {
    const std::filesystem::path path = getExecutablePath();
    this->runtimeName = path.parent_path().append("libyox47.a").string();
}

void Compiler::compile(Program& program, const std::string& outputName) const {
    const std::string assemblyName = outputName + ".s";
    std::ostringstream assembly;
    CodeGenerator generator(assembly);
    program.compile(generator);

    // written only when the whole program is compiled
    std::ofstream ofs(assemblyName);
    ofs << assembly.str();
    ofs.close();
    if (!ofs) {
        throw std::runtime_error("Cannot write the file '" + assemblyName + "'");
    }
    this->link(assemblyName, outputName);
}

void Compiler::link(const std::string& assemblyName, const std::string& outputName) const {
    // not using a shell so the names can have any symbols
    std::vector<std::string> arguments = {"clang++", assemblyName,
        this->runtimeName, "-o", outputName};
    const std::vector<std::string> linkArguments = getLinkArguments();
    arguments.insert(arguments.end(), linkArguments.begin(), linkArguments.end());
    std::vector<char*> argumentsData;
    for (size_t i = 0; i < arguments.size(); i++) {
        argumentsData.push_back(&arguments[i][0]);
    }
    argumentsData.push_back(nullptr);

    pid_t process = 0;
    if (posix_spawnp(&process, argumentsData[0], nullptr, nullptr,
        argumentsData.data(), environ) != 0) {
        throw std::runtime_error("clang++ cannot be started");
    }
    int status = 0;
    if (waitpid(process, &status, 0) != process || status != 0) {
        throw std::runtime_error("clang++ cannot make the program");
    }
}
