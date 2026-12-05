#ifndef CODEGEN_BRANCH_H
#define CODEGEN_BRANCH_H

#include "IRInstruction.h"
#include "AsmEmitter.h"
#include "StackFrame.h"
#include "RegisterAllocator.h"

// PS/CSC/23/0297 - Isaac Seyram Benson: Branches, Comparisons and Loop Jump Code Generation

class CodeGenBranch {
public:
    static bool isBranchOrCompareOp(IROp op);

    static void emit(const IRInstruction& inst,
                     StackFrame& frame,
                     RegisterAllocator& regAlloc,
                     AsmEmitter& emitter);
};

#endif // CODEGEN_BRANCH_H
