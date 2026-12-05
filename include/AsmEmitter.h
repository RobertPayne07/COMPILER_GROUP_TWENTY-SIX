#ifndef ASM_EMITTER_H
#define ASM_EMITTER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <ostream>

// PS/CSC/23/0291 - Ernest Amoako Agyemang: Target Assembly Emitter and Section Builder

class AsmEmitter {
private:
    std::vector<std::string> dataLines;
    std::vector<std::string> textLines;
    std::unordered_map<std::string, std::string> stringLabels;
    std::unordered_map<std::string, std::string> globalVars;
    int stringCount;
    int instructionCount;

public:
    AsmEmitter();

    void addGlobal(const std::string& name, const std::string& initialValue = "0");
    bool hasGlobal(const std::string& name) const;
    std::string addStringLiteral(const std::string& rawString);

    void emitText(const std::string& instruction);
    void emitLabel(const std::string& label);
    void emitComment(const std::string& comment);
    void emitBlankLine();

    std::string buildAssembly() const;
    bool writeToFile(const std::string& filepath) const;
    void dump(std::ostream& out) const;

    int getInstructionCount() const { return instructionCount; }
    const std::vector<std::string>& getTextLines() const { return textLines; }
};

#endif // ASM_EMITTER_H
