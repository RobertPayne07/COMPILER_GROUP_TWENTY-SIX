#ifndef CODEGEN_MEMORY_H
#define CODEGEN_MEMORY_H

#include "IRInstruction.h"
#include "AsmEmitter.h"
#include "StackFrame.h"
#include "RegisterAllocator.h"
#include <string>

// PS/CSC/23/0295 - Judah Fiifi Tawiah: Memory, Variables and Data Segment Code Generation

class CodeGenMemory {
public:
    static bool isIntegerLiteral(const std::string& operand);
    static bool isFloatLiteral(const std::string& operand);
    static bool isBoolLiteral(const std::string& operand);
    static bool isStringLiteral(const std::string& operand);
    static bool isCharLiteral(const std::string& operand);
    static bool isLiteral(const std::string& operand);

    static void loadOperand(const std::string& operand,
                            const std::string& destReg,
                            StackFrame& frame,
                            AsmEmitter& emitter);

    static void storeOperand(const std::string& destVar,
                             const std::string& srcReg,
                             StackFrame& frame,
                             AsmEmitter& emitter);

    static void emitAssign(const IRInstruction& inst,
                           StackFrame& frame,
                           RegisterAllocator& regAlloc,
                           AsmEmitter& emitter);
};

#endif // CODEGEN_MEMORY_H
