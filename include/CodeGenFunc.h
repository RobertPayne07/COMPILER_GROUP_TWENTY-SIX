#ifndef CODEGEN_FUNC_H
#define CODEGEN_FUNC_H

#include "IRInstruction.h"
#include "AsmEmitter.h"
#include "StackFrame.h"
#include "RegisterAllocator.h"
#include <string>
#include <vector>

// PS/CSC/23/0299 - Kweku Andoh: Function Calls, ABI Conventions and Runtime I/O Code Generation

class CodeGenFunc {
public:
    static bool isFuncOrIOOp(IROp op);

    static void emitParamSpills(const std::vector<std::string>& paramNames,
                                StackFrame& frame,
                                RegisterAllocator& regAlloc,
                                AsmEmitter& emitter);

    static void emitCall(const IRInstruction& inst,
                         std::vector<std::string>& pendingParams,
                         StackFrame& frame,
                         RegisterAllocator& regAlloc,
                         AsmEmitter& emitter);

    static void emitReturn(const IRInstruction& inst,
                           StackFrame& frame,
                           AsmEmitter& emitter);

    static void emitPrint(const IRInstruction& inst,
                          StackFrame& frame,
                          RegisterAllocator& regAlloc,
                          AsmEmitter& emitter);

    static void emitRead(const IRInstruction& inst,
                         StackFrame& frame,
                         RegisterAllocator& regAlloc,
                         AsmEmitter& emitter);
};

#endif // CODEGEN_FUNC_H
