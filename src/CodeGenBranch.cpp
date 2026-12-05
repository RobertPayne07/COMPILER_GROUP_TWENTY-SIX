#include "CodeGenBranch.h"
#include "CodeGenMemory.h"

// PS/CSC/23/0297 - Isaac Seyram Benson: CodeGenBranch Implementation

bool CodeGenBranch::isBranchOrCompareOp(IROp op) {
    switch (op) {
        case IROp::EQ:
        case IROp::NEQ:
        case IROp::LT:
        case IROp::LTE:
        case IROp::GT:
        case IROp::GTE:
        case IROp::LABEL:
        case IROp::GOTO:
        case IROp::IF_FALSE_GOTO:
        case IROp::IF_TRUE_GOTO:
            return true;
        default:
            return false;
    }
}

void CodeGenBranch::emit(const IRInstruction& inst,
                         StackFrame& frame,
                         RegisterAllocator& regAlloc,
                         AsmEmitter& emitter) {
    if (inst.op == IROp::LABEL) {
        emitter.emitLabel(inst.result);
        return;
    }

    emitter.emitComment("IR: " + inst.toString());

    switch (inst.op) {
        case IROp::EQ:
        case IROp::NEQ:
        case IROp::LT:
        case IROp::LTE:
        case IROp::GT:
        case IROp::GTE: {
            std::string r1 = regAlloc.allocate();
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);

            // AT&T syntax: cmpq r2, r1 computes (r1 - r2)
            emitter.emitText("cmpq " + r2 + ", " + r1);

            std::string setInst = "sete";
            switch (inst.op) {
                case IROp::EQ:  setInst = "sete";  break;
                case IROp::NEQ: setInst = "setne"; break;
                case IROp::LT:  setInst = "setl";  break;
                case IROp::LTE: setInst = "setle"; break;
                case IROp::GT:  setInst = "setg";  break;
                case IROp::GTE: setInst = "setge"; break;
                default: break;
            }

            emitter.emitText(setInst + " %al");
            emitter.emitText("movzbq %al, %rax");
            CodeGenMemory::storeOperand(inst.result, "%rax", frame, emitter);
            regAlloc.free(r2);
            regAlloc.free(r1);
            break;
        }

        case IROp::GOTO: {
            emitter.emitText("jmp " + inst.result);
            break;
        }

        case IROp::IF_FALSE_GOTO: {
            std::string r1 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            emitter.emitText("cmpq $0, " + r1);
            emitter.emitText("je " + inst.result);
            regAlloc.free(r1);
            break;
        }

        case IROp::IF_TRUE_GOTO: {
            std::string r1 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            emitter.emitText("cmpq $0, " + r1);
            emitter.emitText("jne " + inst.result);
            regAlloc.free(r1);
            break;
        }

        default:
            break;
    }
}
