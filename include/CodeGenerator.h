#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include "AST.h"
#include "IRProgram.h"
#include "AsmEmitter.h"
#include "RegisterAllocator.h"
#include "StackFrame.h"
#include <string>
#include <vector>
#include <unordered_map>

// PS/CSC/23/0301: Main CodeGenerator Pipeline Coordinator (IR to x86-64 Assembly)

class CodeGenerator {
private:
    TargetABI abi;
    AsmEmitter emitter;
    RegisterAllocator regAlloc;
    StackFrame frame;
    std::unordered_map<std::string, std::vector<std::string>> functionParams;

    void collectFunctionParams(const ProgramAST* ast);
    void collectGlobals(const IRProgram& ir, const ProgramAST* ast);
    void prescanFunctionLocals(const std::vector<IRInstruction>& insts,
                               size_t startIdx,
                               size_t endIdx,
                               const std::string& funcName);
    void emitFunction(const std::vector<IRInstruction>& insts,
                      size_t startIdx,
                      size_t endIdx);

public:
    explicit CodeGenerator(TargetABI abi = TargetABI::WIN64);

    void generate(const IRProgram& ir, const ProgramAST* ast = nullptr);
    std::string getAssembly() const;
    bool writeToFile(const std::string& filepath) const;
    const AsmEmitter& getEmitter() const { return emitter; }
    TargetABI getABI() const { return abi; }
};

#endif // CODE_GENERATOR_H
