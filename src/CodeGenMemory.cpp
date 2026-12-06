#include "CodeGenMemory.h"
#include <cctype>
#include <cstdlib>

// PS/CSC/23/0295 - Judah Fiifi Tawiah: CodeGenMemory Implementation

bool CodeGenMemory::isIntegerLiteral(const std::string& operand) {
    if (operand.empty()) return false;
    size_t idx = 0;
    if (operand[0] == '-' || operand[0] == '+') {
        if (operand.size() == 1) return false;
        idx = 1;
    }
    for (; idx < operand.size(); ++idx) {
        if (!std::isdigit(static_cast<unsigned char>(operand[idx]))) {
            return false;
        }
    }
    return true;
}

bool CodeGenMemory::isFloatLiteral(const std::string& operand) {
    if (operand.empty()) return false;
    size_t idx = 0;
    bool sawDot = false;
    bool sawDigit = false;
    if (operand[0] == '-' || operand[0] == '+') {
        idx = 1;
    }
    for (; idx < operand.size(); ++idx) {
        if (operand[idx] == '.') {
            if (sawDot) return false;
            sawDot = true;
        } else if (std::isdigit(static_cast<unsigned char>(operand[idx]))) {
            sawDigit = true;
        } else {
            return false;
        }
    }
    return sawDot && sawDigit;
}

bool CodeGenMemory::isBoolLiteral(const std::string& operand) {
    return operand == "true" || operand == "false";
}

bool CodeGenMemory::isStringLiteral(const std::string& operand) {
    return operand.size() >= 2 && operand.front() == '"' && operand.back() == '"';
}

bool CodeGenMemory::isCharLiteral(const std::string& operand) {
    return operand.size() >= 3 && operand.front() == '\'' && operand.back() == '\'';
}

bool CodeGenMemory::isLiteral(const std::string& operand) {
    return isIntegerLiteral(operand) ||
           isFloatLiteral(operand) ||
           isBoolLiteral(operand) ||
           isStringLiteral(operand) ||
           isCharLiteral(operand);
}

void CodeGenMemory::loadOperand(const std::string& operand,
                                const std::string& destReg,
                                StackFrame& frame,
                                AsmEmitter& emitter) {
    if (isIntegerLiteral(operand)) {
        emitter.emitText("movq $" + operand + ", " + destReg);
        return;
    }

    if (isBoolLiteral(operand)) {
        std::string val = (operand == "true") ? "1" : "0";
        emitter.emitText("movq $" + val + ", " + destReg);
        return;
    }

    if (isCharLiteral(operand)) {
        int asciiVal = static_cast<int>(operand[1]);
        emitter.emitText("movq $" + std::to_string(asciiVal) + ", " + destReg);
        return;
    }

    if (isFloatLiteral(operand)) {
        long long intApprox = static_cast<long long>(std::atof(operand.c_str()));
        emitter.emitText("movq $" + std::to_string(intApprox) + ", " + destReg);
        return;
    }

    if (isStringLiteral(operand)) {
        std::string label = emitter.addStringLiteral(operand);
        emitter.emitText("leaq " + label + "(%rip), " + destReg);
        return;
    }

    // Variable or temporary located in stack frame or global data segment
    std::string memOp = frame.getMemoryOperand(operand);
    emitter.emitText("movq " + memOp + ", " + destReg);
}

void CodeGenMemory::storeOperand(const std::string& destVar,
                                 const std::string& srcReg,
                                 StackFrame& frame,
                                 AsmEmitter& emitter) {
    std::string memOp = frame.getMemoryOperand(destVar);
    emitter.emitText("movq " + srcReg + ", " + memOp);
}

void CodeGenMemory::emitAssign(const IRInstruction& inst,
                               StackFrame& frame,
                               RegisterAllocator& regAlloc,
                               AsmEmitter& emitter) {
    emitter.emitComment("IR: " + inst.toString());
    std::string reg = regAlloc.allocate();
    loadOperand(inst.arg1, reg, frame, emitter);
    storeOperand(inst.result, reg, frame, emitter);
    regAlloc.free(reg);
}
