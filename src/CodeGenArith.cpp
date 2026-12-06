#include "CodeGenArith.h"
#include "CodeGenMemory.h"

// PS/CSC/23/0294 - Jeremiah Adongo Ayinbila: CodeGenArith Implementation

bool CodeGenArith::isArithOrLogicOp(IROp op) {
    switch (op) {
        case IROp::ADD:
        case IROp::SUB:
        case IROp::MUL:
        case IROp::DIV:
        case IROp::MOD:
        case IROp::NEG:
        case IROp::LOGICAL_AND:
        case IROp::LOGICAL_OR:
        case IROp::LOGICAL_NOT:
            return true;
        default:
            return false;
    }
}

void CodeGenArith::emit(const IRInstruction& inst,
                        StackFrame& frame,
                        RegisterAllocator& regAlloc,
                        AsmEmitter& emitter) {
    emitter.emitComment("IR: " + inst.toString());

    switch (inst.op) {
        case IROp::ADD: {
            std::string r1 = regAlloc.allocate();
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);
            emitter.emitText("addq " + r2 + ", " + r1);
            CodeGenMemory::storeOperand(inst.result, r1, frame, emitter);
            regAlloc.free(r2);
            regAlloc.free(r1);
            break;
        }

        case IROp::SUB: {
            std::string r1 = regAlloc.allocate();
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);
            emitter.emitText("subq " + r2 + ", " + r1);
            CodeGenMemory::storeOperand(inst.result, r1, frame, emitter);
            regAlloc.free(r2);
            regAlloc.free(r1);
            break;
        }

        case IROp::MUL: {
            std::string r1 = regAlloc.allocate();
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);
            emitter.emitText("imulq " + r2 + ", " + r1);
            CodeGenMemory::storeOperand(inst.result, r1, frame, emitter);
            regAlloc.free(r2);
            regAlloc.free(r1);
            break;
        }

        case IROp::DIV: {
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, "%rax", frame, emitter);
            emitter.emitText("cqto");
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);
            emitter.emitText("idivq " + r2);
            CodeGenMemory::storeOperand(inst.result, "%rax", frame, emitter);
            regAlloc.free(r2);
            break;
        }

        case IROp::MOD: {
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, "%rax", frame, emitter);
            emitter.emitText("cqto");
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);
            emitter.emitText("idivq " + r2);
            CodeGenMemory::storeOperand(inst.result, "%rdx", frame, emitter);
            regAlloc.free(r2);
            break;
        }

        case IROp::NEG: {
            std::string r1 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            emitter.emitText("negq " + r1);
            CodeGenMemory::storeOperand(inst.result, r1, frame, emitter);
            regAlloc.free(r1);
            break;
        }

        case IROp::LOGICAL_AND: {
            std::string r1 = regAlloc.allocate();
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            emitter.emitText("cmpq $0, " + r1);
            emitter.emitText("setne %al");
            emitter.emitText("movzbq %al, " + r1);
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);
            emitter.emitText("cmpq $0, " + r2);
            emitter.emitText("setne %al");
            emitter.emitText("movzbq %al, " + r2);
            emitter.emitText("andq " + r2 + ", " + r1);
            CodeGenMemory::storeOperand(inst.result, r1, frame, emitter);
            regAlloc.free(r2);
            regAlloc.free(r1);
            break;
        }

        case IROp::LOGICAL_OR: {
            std::string r1 = regAlloc.allocate();
            std::string r2 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            emitter.emitText("cmpq $0, " + r1);
            emitter.emitText("setne %al");
            emitter.emitText("movzbq %al, " + r1);
            CodeGenMemory::loadOperand(inst.arg2, r2, frame, emitter);
            emitter.emitText("cmpq $0, " + r2);
            emitter.emitText("setne %al");
            emitter.emitText("movzbq %al, " + r2);
            emitter.emitText("orq " + r2 + ", " + r1);
            CodeGenMemory::storeOperand(inst.result, r1, frame, emitter);
            regAlloc.free(r2);
            regAlloc.free(r1);
            break;
        }

        case IROp::LOGICAL_NOT: {
            std::string r1 = regAlloc.allocate();
            CodeGenMemory::loadOperand(inst.arg1, r1, frame, emitter);
            emitter.emitText("cmpq $0, " + r1);
            emitter.emitText("sete %al");
            emitter.emitText("movzbq %al, " + r1);
            CodeGenMemory::storeOperand(inst.result, r1, frame, emitter);
            regAlloc.free(r1);
            break;
        }

        default:
            break;
    }
}
