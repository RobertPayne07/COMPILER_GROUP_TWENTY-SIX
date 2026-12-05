#include "AsmEmitter.h"
#include <sstream>
#include <fstream>

// PS/CSC/23/0291 - Ernest Amoako Agyemang: AsmEmitter Implementation

AsmEmitter::AsmEmitter() : stringCount(0), instructionCount(0) {}

void AsmEmitter::addGlobal(const std::string& name, const std::string& initialValue) {
    if (globalVars.find(name) == globalVars.end()) {
        globalVars[name] = initialValue;
        dataLines.push_back(name + ":");
        dataLines.push_back("    .quad " + initialValue);
    }
}

bool AsmEmitter::hasGlobal(const std::string& name) const {
    return globalVars.find(name) != globalVars.end();
}

std::string AsmEmitter::addStringLiteral(const std::string& rawString) {
    auto it = stringLabels.find(rawString);
    if (it != stringLabels.end()) {
        return it->second;
    }

    std::string label = ".Lstr" + std::to_string(stringCount++);
    stringLabels[rawString] = label;

    std::string quoted = rawString;
    if (quoted.empty() || quoted.front() != '"') {
        quoted = "\"" + quoted + "\"";
    }

    dataLines.push_back(label + ":");
    dataLines.push_back("    .asciz " + quoted);
    return label;
}

void AsmEmitter::emitText(const std::string& instruction) {
    textLines.push_back("    " + instruction);
    instructionCount++;
}

void AsmEmitter::emitLabel(const std::string& label) {
    textLines.push_back(label + ":");
}

void AsmEmitter::emitComment(const std::string& comment) {
    textLines.push_back("    # " + comment);
}

void AsmEmitter::emitBlankLine() {
    textLines.push_back("");
}

std::string AsmEmitter::buildAssembly() const {
    std::ostringstream ss;

    ss << "# ========================================================\n";
    ss << "# Generated x86-64 Assembly (COMPILER_GROUP_ONE Phase 4)\n";
    ss << "# ========================================================\n\n";

    ss << ".section .data\n";
    ss << ".Lfmt_int:\n";
    ss << "    .asciz \"%lld\\n\"\n";
    ss << ".Lfmt_str:\n";
    ss << "    .asciz \"%s\\n\"\n";
    ss << ".Lfmt_read:\n";
    ss << "    .asciz \"%lld\"\n";

    for (const auto& line : dataLines) {
        ss << line << "\n";
    }

    ss << "\n.section .text\n";
    ss << ".globl main\n";
    ss << ".extern printf\n";
    ss << ".extern scanf\n\n";

    for (const auto& line : textLines) {
        ss << line << "\n";
    }

    return ss.str();
}

bool AsmEmitter::writeToFile(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) {
        return false;
    }
    out << buildAssembly();
    return true;
}

void AsmEmitter::dump(std::ostream& out) const {
    out << buildAssembly();
}
