#ifndef STACK_FRAME_H
#define STACK_FRAME_H

#include "AsmEmitter.h"
#include <string>
#include <unordered_map>
#include <unordered_set>

// PS/CSC/23/0293 - Mohammed Abdul Hamid: Stack Frame and Activation Record Manager

class StackFrame {
private:
    std::string functionName;
    std::unordered_map<std::string, int> varOffsets;
    std::unordered_set<std::string> globalVars;
    int nextOffset;

public:
    StackFrame();

    void registerGlobal(const std::string& name);
    bool isGlobal(const std::string& name) const;

    void resetForFunction(const std::string& funcName);
    const std::string& getFunctionName() const { return functionName; }

    int allocateSlot(const std::string& name);
    bool hasSlot(const std::string& name) const;
    int getOffset(const std::string& name) const;
    std::string getMemoryOperand(const std::string& name);

    int getRawLocalSize() const { return nextOffset; }
    int getAlignedFrameSize(int shadowSpace = 32) const;

    void emitPrologue(AsmEmitter& emitter, int shadowSpace = 32) const;
    void emitEpilogue(AsmEmitter& emitter) const;
};

#endif // STACK_FRAME_H
