#include <spawn.h>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <sys/wait.h>
#include <filesystem>
#include <mach-o/dyld.h>

#include "src/lang/compiler/Compiler.h"
#include "src/lang/compiler/CodeGenerator.h"


extern char** environ;


Compiler::Compiler() {
    uint32_t size = 0;
    // the first call only finds how long the path is
    _NSGetExecutablePath(nullptr, &size);
    std::string path(size, '\0');
    if (_NSGetExecutablePath(&path[0], &size) != 0) {
        throw std::runtime_error("The place of the compiler cannot be found");
    }
    // without the zeros at the end
    path = path.c_str();
    this->runtimeName =
        std::filesystem::canonical(path).replace_filename("libyox47.a").string();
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
    std::string arguments[] = {"clang++", "-arch", "arm64", assemblyName,
        this->runtimeName, "-o", outputName};
    const size_t count = sizeof(arguments) / sizeof(arguments[0]);
    char* argumentsData[count + 1] = {};
    for (size_t i = 0; i < count; i++) {
        argumentsData[i] = &arguments[i][0];
    }

    pid_t process = 0;
    if (posix_spawnp(&process, argumentsData[0], nullptr, nullptr,
        argumentsData, environ) != 0) {
        throw std::runtime_error("clang++ cannot be started");
    }
    int status = 0;
    if (waitpid(process, &status, 0) != process || status != 0) {
        throw std::runtime_error("clang++ cannot make the program");
    }
}
