#include "CodeGenFunc.h"
#include "CodeGenMemory.h"

// PS/CSC/23/0299 - Kweku Andoh: CodeGenFunc Implementation

bool CodeGenFunc::isFuncOrIOOp(IROp op) {
    switch (op) {
        case IROp::PARAM:
        case IROp::CALL:
        case IROp::RETURN:
        case IROp::PRINT:
        case IROp::READ:
            return true;
        default:
            return false;
    }
}

void CodeGenFunc::emitParamSpills(const std::vector<std::string>& paramNames,
                                  StackFrame& frame,
                                  RegisterAllocator& regAlloc,
                                  AsmEmitter& emitter) {
    if (paramNames.empty()) return;

    emitter.emitComment("Store incoming function arguments into stack slots");
    size_t maxRegArgs = regAlloc.getMaxArgRegisters();

    for (size_t i = 0; i < paramNames.size(); ++i) {
        if (i < maxRegArgs) {
            std::string argReg = regAlloc.getArgRegister(i);
            CodeGenMemory::storeOperand(paramNames[i], argReg, frame, emitter);
        } else {
            // Stack-passed arguments sit above saved %rbp and return address (+16(%rbp))
            int stackArgOffset = 16 + regAlloc.getShadowSpaceSize() + static_cast<int>((i - maxRegArgs) * 8);
            emitter.emitText("movq " + std::to_string(stackArgOffset) + "(%rbp), %rax");
            CodeGenMemory::storeOperand(paramNames[i], "%rax", frame, emitter);
        }
    }
}

void CodeGenFunc::emitCall(const IRInstruction& inst,
                           std::vector<std::string>& pendingParams,
                           StackFrame& frame,
                           RegisterAllocator& regAlloc,
                           AsmEmitter& emitter) {
    emitter.emitComment("IR: " + inst.toString());

    size_t maxRegArgs = regAlloc.getMaxArgRegisters();
    size_t numParams = pendingParams.size();
    size_t extraStackArgs = (numParams > maxRegArgs) ? (numParams - maxRegArgs) : 0;

    // Maintain 16-byte stack alignment if pushing an odd number of extra stack arguments
    bool padStack = (extraStackArgs % 2 != 0);
    if (padStack) {
        emitter.emitText("subq $8, %rsp");
    }

    // Push stack arguments in reverse order
    if (extraStackArgs > 0) {
        for (size_t i = numParams; i > maxRegArgs; --i) {
            CodeGenMemory::loadOperand(pendingParams[i - 1], "%rax", frame, emitter);
            emitter.emitText("pushq %rax");
        }
    }

    // Load register arguments according to target ABI
    size_t regArgCount = (numParams < maxRegArgs) ? numParams : maxRegArgs;
    for (size_t i = 0; i < regArgCount; ++i) {
        std::string argReg = regAlloc.getArgRegister(i);
        CodeGenMemory::loadOperand(pendingParams[i], argReg, frame, emitter);
    }

    if (regAlloc.getABI() == TargetABI::SYSV64) {
        emitter.emitText("xorl %eax, %eax");
    }

    emitter.emitText("call " + inst.arg1);

    // Reclaim extra stack argument space
    int cleanupBytes = static_cast<int>(extraStackArgs * 8) + (padStack ? 8 : 0);
    if (cleanupBytes > 0) {
        emitter.emitText("addq $" + std::to_string(cleanupBytes) + ", %rsp");
    }

    if (!inst.result.empty()) {
        CodeGenMemory::storeOperand(inst.result, "%rax", frame, emitter);
    }

    pendingParams.clear();
}

void CodeGenFunc::emitReturn(const IRInstruction& inst,
                             StackFrame& frame,
                             AsmEmitter& emitter) {
    emitter.emitComment("IR: " + inst.toString());

    if (!inst.arg1.empty()) {
        CodeGenMemory::loadOperand(inst.arg1, "%rax", frame, emitter);
    } else if (frame.getFunctionName() == "main") {
        emitter.emitText("xorq %rax, %rax");
    }

    emitter.emitText("jmp .Lret_" + frame.getFunctionName());
}

void CodeGenFunc::emitPrint(const IRInstruction& inst,
                            StackFrame& frame,
                            RegisterAllocator& regAlloc,
                            AsmEmitter& emitter) {
    emitter.emitComment("IR: " + inst.toString());

    std::string fmtReg = regAlloc.getArgRegister(0);
    std::string valReg = regAlloc.getArgRegister(1);

    if (CodeGenMemory::isStringLiteral(inst.arg1)) {
        emitter.emitText("leaq .Lfmt_str(%rip), " + fmtReg);
    } else {
        emitter.emitText("leaq .Lfmt_int(%rip), " + fmtReg);
    }

    CodeGenMemory::loadOperand(inst.arg1, valReg, frame, emitter);

    if (regAlloc.getABI() == TargetABI::SYSV64) {
        emitter.emitText("xorl %eax, %eax");
    }

    emitter.emitText("call printf");
}

void CodeGenFunc::emitRead(const IRInstruction& inst,
                           StackFrame& frame,
                           RegisterAllocator& regAlloc,
                           AsmEmitter& emitter) {
    emitter.emitComment("IR: " + inst.toString());

    std::string fmtReg = regAlloc.getArgRegister(0);
    std::string ptrReg = regAlloc.getArgRegister(1);

    emitter.emitText("leaq .Lfmt_read(%rip), " + fmtReg);
    std::string memOp = frame.getMemoryOperand(inst.arg1);
    emitter.emitText("leaq " + memOp + ", " + ptrReg);

    if (regAlloc.getABI() == TargetABI::SYSV64) {
        emitter.emitText("xorl %eax, %eax");
    }

    emitter.emitText("call scanf");
}
