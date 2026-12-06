#ifndef CODEGEN_ARITH_H
#define CODEGEN_ARITH_H

#include "IRInstruction.h"
#include "AsmEmitter.h"
#include "StackFrame.h"
#include "RegisterAllocator.h"

// PS/CSC/23/0294 - Jeremiah Adongo Ayinbila: Arithmetic, Unary and Logical Code Generation

class CodeGenArith {
public:
    static bool isArithOrLogicOp(IROp op);

    static void emit(const IRInstruction& inst,
                     StackFrame& frame,
                     RegisterAllocator& regAlloc,
                     AsmEmitter& emitter);
};

#endif // CODEGEN_ARITH_H
