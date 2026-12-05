#include "StackFrame.h"

// PS/CSC/23/0293 - Mohammed Abdul Hamid: StackFrame Implementation

StackFrame::StackFrame() : functionName(""), nextOffset(0) {}

void StackFrame::registerGlobal(const std::string& name) {
    globalVars.insert(name);
}

bool StackFrame::isGlobal(const std::string& name) const {
    return globalVars.find(name) != globalVars.end();
}

void StackFrame::resetForFunction(const std::string& funcName) {
    functionName = funcName;
    varOffsets.clear();
    nextOffset = 0;
}

int StackFrame::allocateSlot(const std::string& name) {
    auto it = varOffsets.find(name);
    if (it != varOffsets.end()) {
        return it->second;
    }
    nextOffset += 8;
    varOffsets[name] = -nextOffset;
    return -nextOffset;
}

bool StackFrame::hasSlot(const std::string& name) const {
    return varOffsets.find(name) != varOffsets.end();
}

int StackFrame::getOffset(const std::string& name) const {
    auto it = varOffsets.find(name);
    if (it != varOffsets.end()) {
        return it->second;
    }
    return 0;
}

std::string StackFrame::getMemoryOperand(const std::string& name) {
    if (isGlobal(name)) {
        return name + "(%rip)";
    }
    int offset = allocateSlot(name);
    return std::to_string(offset) + "(%rbp)";
}

int StackFrame::getAlignedFrameSize(int shadowSpace) const {
    int total = nextOffset + shadowSpace;
    if (total == 0) {
        return 16;
    }
    // Round up to nearest multiple of 16 bytes for x86-64 stack alignment
    return ((total + 15) / 16) * 16;
}

void StackFrame::emitPrologue(AsmEmitter& emitter, int shadowSpace) const {
    int frameSize = getAlignedFrameSize(shadowSpace);
    emitter.emitComment("Function prologue for " + functionName);
    emitter.emitText("pushq %rbp");
    emitter.emitText("movq %rsp, %rbp");
    emitter.emitText("subq $" + std::to_string(frameSize) + ", %rsp");
}

void StackFrame::emitEpilogue(AsmEmitter& emitter) const {
    emitter.emitComment("Function epilogue for " + functionName);
    emitter.emitText("movq %rbp, %rsp");
    emitter.emitText("popq %rbp");
    emitter.emitText("ret");
}
