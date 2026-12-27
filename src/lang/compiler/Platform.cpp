#include <stdexcept>
#include <filesystem>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

#include "src/lang/compiler/Platform.h"


#ifdef __APPLE__

std::string getSymbolName(const std::string& functionName) {
    return "_" + functionName;
}

std::string getPageAddress(const std::string& label) {
    return label + "@PAGE";
}

std::string getPageOffset(const std::string& label) {
    return label + "@PAGEOFF";
}

std::string getCodeSection() {
    return ".section __TEXT,__text";
}

std::string getDataSection() {
    return ".section __DATA,__const";
}

std::string getTextSection() {
    return ".section __TEXT,__cstring";
}

std::string getAssemblyEnd() {
    return "";
}

std::string getExecutablePath() {
    uint32_t size = 0;
    // the first call only finds how long the path is
    _NSGetExecutablePath(nullptr, &size);
    std::string path(size, '\0');
    if (_NSGetExecutablePath(&path[0], &size) != 0) {
        throw std::runtime_error("The place of the compiler cannot be found");
    }
    // without the zeros at the end
    path = path.c_str();
    return std::filesystem::canonical(path).string();
}

std::vector<std::string> getLinkArguments() {
    return {"-arch", "arm64"};
}

#else

std::string getSymbolName(const std::string& functionName) {
    return functionName;
}

std::string getPageAddress(const std::string& label) {
    return label;
}

std::string getPageOffset(const std::string& label) {
    return ":lo12:" + label;
}

std::string getCodeSection() {
    return ".text";
}

std::string getDataSection() {
    return ".section .data.rel.ro,\"aw\"";
}

std::string getTextSection() {
    return ".section .rodata";
}

std::string getAssemblyEnd() {
    // the program does not need a stack with instructions in it
    return ".section .note.GNU-stack,\"\",%progbits\n";
}

std::string getExecutablePath() {
    return std::filesystem::canonical("/proc/self/exe").string();
}

std::vector<std::string> getLinkArguments() {
    return {};
}

#endif
